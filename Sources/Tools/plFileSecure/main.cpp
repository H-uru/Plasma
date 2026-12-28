/*==LICENSE==*

CyanWorlds.com Engine - MMOG client, server and tools
Copyright (C) 2011  Cyan Worlds, Inc.

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.

Additional permissions under GNU GPL version 3 section 7

If you modify this Program, or any covered work, by linking or
combining it with any of RAD Game Tools Bink SDK, Autodesk 3ds Max SDK,
NVIDIA PhysX SDK, Microsoft DirectX SDK, OpenSSL library, Independent
JPEG Group JPEG library, Microsoft Windows Media SDK, or Apple QuickTime SDK
(or a modified version of those libraries),
containing parts covered by the terms of the Bink SDK EULA, 3ds Max EULA,
PhysX SDK EULA, DirectX SDK EULA, OpenSSL and SSLeay licenses, IJG
JPEG Library README, Windows Media SDK EULA, or QuickTime SDK EULA, the
licensors of this Program grant you additional
permission to convey the resulting work. Corresponding Source for a
non-source form of such a combination shall include the source code for
the parts of OpenSSL and IJG JPEG Library used as well as that of the covered
work.

You can contact Cyan Worlds, Inc. by email legal@cyan.com
 or by snail mail at:
      Cyan Worlds, Inc.
      14617 N Newport Hwy
      Mead, WA   99021

*==LICENSE==*/

#include <ctime>
#include <string>
#include <algorithm>
#include <string_theory/stdio>

#include "plProduct.h"
#include "plCmdParser.h"
#include "hsMain.inl"
#include "plFile/plSecureStream.h"

static void PrintUsage(const ST::string& exeName)
{
    ST::printf("Plasma Secure File Helper\n{}\n\n", plProduct::ProductString());

    ST::printf("Secures Uru files and generates encryption.key files.\n\n");

    ST::printf("Usage:\n");
    ST::printf("\t{} [options] DIRECTORY EXT\n", exeName);
    ST::printf("\t{} --generate [options]\n\n", exeName);

    ST::printf("When DIRECTORY and EXT are provided, the specify the directory and extension\n");
    ST::printf("of files to secure. These options cannot be used with --generate. By default\n");
    ST::printf("it uses the {} file in the current directory for the\n", plSecureStream::kKeyFilename);
    ST::printf("encryption key (or the default key if no file exists). The --default and --key\n");
    ST::printf("options can be used to override this behaviour.\n\n");

    ST::printf("Available options:\n");
    ST::printf("\t--generate\t\tGenerates a random key and writes it to a {}\n", plSecureStream::kKeyFilename);
    ST::printf("\t\t\t\tfile in the current directory. Cannot be used with other commands.\n");

    ST::printf("\t--default\t\tIf used with --generate, creates a {} file\n", plSecureStream::kKeyFilename);
    ST::printf("\t\t\t\twith the default key. Otherwise, it secures with the default key.\n");

    ST::printf("\t--key KEY\t\tIf used with --generate, creates a {} file\n", plSecureStream::kKeyFilename);
    ST::printf("\t\t\t\twith the specified key. Othwerise, it secures with the specified key.\n");
    ST::printf("\t\t\t\tThe key must be specified in big endian hexadecimal format.\n");

    ST::printf("\t--help\t\t\tDisplay this help message\n");
}

static bool ParseKey(const char* buf, uint32_t& val)
{
    char kMap[256];
    memset(kMap, -1, 256);
    size_t i;

    for (i = '0'; i <= '9'; i++)
        kMap[i] = i - '0';
    for (i = 'A'; i <= 'F'; i++)
        kMap[i] = (i - 'A') + 10;
    for (i = 'a'; i <= 'f'; i++)
        kMap[i] = (i - 'a') + 10;

    for (i = 0; i < 8; i++) {
        if (kMap[(size_t)buf[i]] == -1) {
            ST::printf(stderr, "Error: Invalid character in key string\n");
            return false;
        }
    }

    val = (kMap[(size_t)buf[0]] * 0x10000000) + (kMap[(size_t)buf[1]] * 0x01000000) +
          (kMap[(size_t)buf[2]] * 0x00100000) + (kMap[(size_t)buf[3]] * 0x00010000) +
          (kMap[(size_t)buf[4]] * 0x00001000) + (kMap[(size_t)buf[5]] * 0x00000100) +
          (kMap[(size_t)buf[6]] * 0x00000010) + (kMap[(size_t)buf[7]] * 0x00000001);

    return true;
}

static void GenerateKey(uint32_t* providedKey)
{
    uint32_t key[4];
    if (providedKey != nullptr) {
        memcpy(key, providedKey, std::size(key) * sizeof(uint32_t));
    } else {
        srand((unsigned)time(nullptr));
        double randNum = (double)rand() / (double)RAND_MAX; // converts to 0..1
        uint32_t keyNum = (uint32_t)(randNum * (double)0xFFFFFFFF); // multiply it by the max unsigned 32-bit int
        key[0] = keyNum;

        randNum = (double)rand() / (double)RAND_MAX;
        keyNum = (uint32_t)(randNum * (double)0xFFFFFFFF);
        key[1] = keyNum;

        randNum = (double)rand() / (double)RAND_MAX;
        keyNum = (uint32_t)(randNum * (double)0xFFFFFFFF);
        key[2] = keyNum;

        randNum = (double)rand() / (double)RAND_MAX;
        keyNum = (uint32_t)(randNum * (double)0xFFFFFFFF);
        key[3] = keyNum;
    }

    hsUNIXStream out;
    out.Open(plSecureStream::kKeyFilename, "wb");
    out.Write(sizeof(uint32_t) * std::size(key), (void*)key);
}

static void SecureFiles(const plFileName& dir, const ST::string& ext, uint32_t* key)
{
    std::vector<plFileName> files = plFileSystem::ListDir(dir, ext.c_str());
    for (auto iter = files.begin(); iter != files.end(); ++iter)
    {
        ST::printf("securing: {}\n", iter->GetFileName());
        plSecureStream::FileEncrypt(*iter, key);
    }
}

static int hsMain(std::vector<ST::string> args)
{
    bool generatingKey = false;
    bool useKey = false;
    plFileName directory;
    ST::string ext;
    uint32_t key[4];

    enum { kArgDirectory, kArgExtension, kArgGenerate, kArgDefault, kArgKey, kArgHelp1, kArgHelp2 };
    const plCmdArgDef cmdLineArgs[] = {
        { kCmdArgOptional | kCmdTypeString, "directory",  kArgDirectory},
        { kCmdArgOptional | kCmdTypeString, "extension",  kArgExtension},
        { kCmdArgFlagged  | kCmdTypeBool,   "generate",   kArgGenerate},
        { kCmdArgFlagged  | kCmdTypeBool,   "default",    kArgDefault},
        { kCmdArgFlagged  | kCmdTypeString, "key",        kArgKey},
        { kCmdArgFlagged  | kCmdTypeBool,   "help",       kArgHelp1},
        { kCmdArgFlagged  | kCmdTypeBool,   "?",          kArgHelp2},
    };

    plCmdParser cmdParser(cmdLineArgs, std::size(cmdLineArgs));
    if (!cmdParser.Parse(args)) {
        ST::printf(stderr, "An error occurred while parsing the provided arguments.\n");
        ST::printf(stderr, "Use the --help option to display usage information.\n");
        return 1;
    }

    plFileName exeName = plFileName(cmdParser.GetProgramName());
    if (cmdParser.GetBool(kArgHelp1) || cmdParser.GetBool(kArgHelp2)) {
        PrintUsage(exeName.GetFileName());
        return 0;
    }

    if (cmdParser.IsSpecified(kArgGenerate))
        generatingKey = true;

    if (!generatingKey && (!cmdParser.IsSpecified(kArgDirectory) || !cmdParser.IsSpecified(kArgExtension))) {
        PrintUsage(exeName.GetFileName());
        return 1;
    }

    if (generatingKey && (cmdParser.IsSpecified(kArgDirectory) || cmdParser.IsSpecified(kArgExtension))) {
        PrintUsage(exeName.GetFileName());
        return 1;
    }

    if (cmdParser.IsSpecified(kArgDefault) && cmdParser.IsSpecified(kArgKey)) {
        PrintUsage(exeName.GetFileName());
        return 1;
    }

    if (cmdParser.IsSpecified(kArgDefault)) {
        unsigned memSize = std::min(std::size(key), std::size(plSecureStream::kDefaultKey));
        memSize *= sizeof(uint32_t);
        memcpy(key, plSecureStream::kDefaultKey, memSize);

        useKey = true;
    }

    if (cmdParser.IsSpecified(kArgKey)) {
        ST::string keyStr = cmdParser.GetString(kArgKey);
        if (keyStr.size() != 32) {
            ST::printf(stderr, "Error: key must be exactly 32 Hex characters, in network byte order.\n");
            ST::printf(stderr, "Example: To use the key { 0x01234567, 0x89ABCDEF, 0x01234567, 0x89ABCDEF } :\n");
            ST::printf(stderr, "    {} --key 0123456789ABCDEF0123456789ABCDEF\n", exeName);
            return 1;
        }

        const char* keyChars = keyStr.c_str();
        for (size_t i = 0; i < 4; i++) {
            if (!ParseKey(&keyChars[i*8], key[i]))
                return 1;
        }

        useKey = true;
    }

    if (cmdParser.IsSpecified(kArgDirectory))
        directory = cmdParser.GetString(kArgDirectory);

    if (cmdParser.IsSpecified(kArgExtension))
        ext = cmdParser.GetString(kArgExtension);


    if (generatingKey) {
        GenerateKey(useKey ? key : nullptr);
        return 0;
    }

    // Make sure ext is a real pattern, or we won't find anything
    if (ext.front() == '.')
        ext = "*" + ext;
    else if (ext.front() != '*')
        ext = "*." + ext;

    if (!useKey)
        plSecureStream::GetSecureEncryptionKey(plSecureStream::kKeyFilename, key, std::size(key));

    SecureFiles(directory, ext, key);
    return 0;
}
