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
#ifndef plAvatarSDLModifier_inc
#define plAvatarSDLModifier_inc

#include "HeadSpin.h"

#include "pnNetCommon/plSDLTypes.h"

#include "plModifier/plSDLModifier.h"


//
// This modifier is responsible for sending and recving 
// an avatar's state
//
class plStateDataRecord;
class plArmatureMod;
class plAnimStage;
class plAvBrainGeneric;
class plAvBrainClimb;
class plAvBrainDrive;

class plAvatarPhysicalSDLModifier : public plSDLModifier
{
protected:
    static ST::string kStrPosition;
    static ST::string kStrRotation;
    static ST::string kStrSubworld;

    void ISetCurrentStateFrom(const plStateDataRecord* srcState) override;
    void IPutCurrentStateIn(plStateDataRecord* dstState) override;

    uint32_t IApplyModFlags(uint32_t sendFlags) override { return (sendFlags | plSynchedObject::kDontPersistOnServer | plSynchedObject::kIsAvatarState); }

public:
    CLASSNAME_REGISTER( plAvatarPhysicalSDLModifier );
    GETINTERFACE_ANY( plAvatarPhysicalSDLModifier, plSDLModifier);

    const ST::string& GetSDLName() const override { return kSDLAvatarPhysical; }

};

class plAvatarSDLModifier : public plSDLModifier
{
protected:
    static ST::string kStrBrainStack;
    static ST::string kStrInvisibilityLevel;

    // var labels 
    struct StandardStageVarNames
    {
        static ST::string kStrName;
        static ST::string kStrNumLoops;
        static ST::string kStrForward;
        static ST::string kStrBackward;
        static ST::string kStrStageAdvance;
        static ST::string kStrStageRegress;
        static ST::string kStrNotifyEnter;
        static ST::string kStrNotifyLoop;
        static ST::string kStrNotifyStageAdvance;
        static ST::string kStrNotifyStageRegress;
        static ST::string kStrUseGlobalCoords;
        static ST::string kStrLocalTime;
        static ST::string kStrCurrentLoop;
        static ST::string kStrIsAttached;
    };

    struct GenericBrainVarNames
    {
        static ST::string kStrStages;
        static ST::string kStrCurrentStage;
        static ST::string kStrFreezePhysicalAtEnd;
        static ST::string kStrCallbackRcvr;
        static ST::string kStrMovingForward;
        static ST::string kStrExitFlags;
        static ST::string kStrType;
        static ST::string kStrMode;
        static ST::string kStrFadeIn;
        static ST::string kStrFadeOut;
        static ST::string kStrMoveMode;
        static ST::string kStrBodyUsage;
    }; 


    struct BrainUnionVarNames
    {
        static ST::string kGenericBrain;
        static ST::string kClimbBrain;
        static ST::string kDriveBrain;
    };

    /** Top level: gets the current avatar brain state for any number of brains
        of varying type from the data record into the avatar.
        Will destroy all optional brains and recreate them from the incoming SDL. */
    void ISetCurrentStateFrom(const plStateDataRecord* srcState) override;
    /** Set the base state for the avatar. This primarily consists of the state of the
        human brain, which is required for all avatars. */
    void ISetBaseAvatarStateFrom(plArmatureMod *avMod, const plStateDataRecord* src);
    /** We found a generic brain in the SDL stream. Build the corresponding brain and attach it. */
    bool ISetGenericBrainFrom(plArmatureMod *avMod, const plStateDataRecord* srcState);
    /** We found a climb brain in the SDL stream. Build the corresponding brain and attach it. */
    void ISetClimbBrainFrom(plArmatureMod *avMod, const plStateDataRecord* src);
    /** We found a drive brain in the SDL stream. Build the corresponding brain and attach it. */
    void ISetDriveBrainFrom(plArmatureMod *avMod, const plStateDataRecord* src);
    /** Generic brains have multiple "stages" parse *one* out of the SDL stream and return it. */
    plAnimStage * IGetStageFrom(plArmatureMod *avMod, const plStateDataRecord* srcState);

    void IPutCurrentStateIn(plStateDataRecord* dstState) override;
    void IPutBaseAvatarStateIn(plArmatureMod *avMod, plStateDataRecord* dst);
    void IPutGenericBrainIn(plArmatureMod *avMod, plAvBrainGeneric *brain, plStateDataRecord* dstState);
    void IPutClimbBrainIn(plArmatureMod *avMod, plAvBrainClimb *brain, plStateDataRecord* dstState);
    void IPutDriveBrainIn(plArmatureMod *avMod, plAvBrainDrive *brain, plStateDataRecord* dstState);
    bool IPutStageIn(plArmatureMod *avMod, plAnimStage *stage, plStateDataRecord* dstState);
    
    uint32_t IApplyModFlags(uint32_t sendFlags) override { return (sendFlags | plSynchedObject::kDontPersistOnServer | plSynchedObject::kIsAvatarState); }

public:
    CLASSNAME_REGISTER( plAvatarSDLModifier );
    GETINTERFACE_ANY( plAvatarSDLModifier, plSDLModifier);

    const ST::string& GetSDLName() const override { return kSDLAvatar; }

    // trying a new approach, which is to let the climb brain read its own SDL.
    // this allows us to synch protected data members with either creating a friend
    // relationship or punching a lot of hole's in the object's encapsulation
    struct ClimbBrainVarNames
    {
        static ST::string kStrCurMode;
        static ST::string kStrNextMode;
        static ST::string kStrAllowedDirections;
        static ST::string kStrAllowedDismounts;
        static ST::string kStrVertProbeLength;
        static ST::string kStrHorizProbeLength;
        static ST::string kStrCurStageAttached;
        static ST::string kStrCurStage;
        static ST::string kStrCurStageTime;
        static ST::string kStrCurStageStrength;
        static ST::string kStrExitStageAttached;
        static ST::string kStrExitStage;
        static ST::string kStrExitStageTime;
        static ST::string kStrExitStageStrength;
    };
};

#endif  // plAvatarSDLModifier_inc
