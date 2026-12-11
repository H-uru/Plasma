# /*==LICENSE==*
#
# CyanWorlds.com Engine - MMOG client, server and tools
# Copyright (C) 2011  Cyan Worlds, Inc.
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program.  If not, see <http://www.gnu.org/licenses/>.
#
# Additional permissions under GNU GPL version 3 section 7
#
# If you modify this Program, or any covered work, by linking or
# combining it with any of RAD Game Tools Bink SDK, Autodesk 3ds Max SDK,
# NVIDIA PhysX SDK, Microsoft DirectX SDK, OpenSSL library, Independent
# JPEG Group JPEG library, Microsoft Windows Media SDK, or Apple QuickTime SDK
# (or a modified version of those libraries),
# containing parts covered by the terms of the Bink SDK EULA, 3ds Max EULA,
# PhysX SDK EULA, DirectX SDK EULA, OpenSSL and SSLeay licenses, IJG
# JPEG Library README, Windows Media SDK EULA, or QuickTime SDK EULA, the
# licensors of this Program grant you additional
# permission to convey the resulting work. Corresponding Source for a
# non-source form of such a combination shall include the source code for
# the parts of OpenSSL and IJG JPEG Library used as well as that of the covered
# work.
#
# You can contact Cyan Worlds, Inc. by email legal@cyan.com
#  or by snail mail at:
#       Cyan Worlds, Inc.
#       14617 N Newport Hwy
#       Mead, WA   99021
#
# *==LICENSE==*/
"""
Module: PelletBahroCave.py #----->Formerly BahroCave02.py
Age: PelletBahroCave #----->Formerly BahroCave02
Date: March 2004
"""

from Plasma import *
from PlasmaTypes import *
from PlasmaConstants import *
from PlasmaKITypes import *
from xPsnlVaultSDL import *


# ---------
# max wiring
# ---------

symbolStates = ['State 1','State 2','State 3','State 4','State 5','State 6','State 7']

SDLGotPellet   = ptAttribString(1,"SDL: got pellet")
RespDropPellet   = ptAttribResponder(2,"resp: got pellet",['upper','lower'],netForce=1)
RespFadeInPellet   = ptAttribResponder(3,"resp: fade-in pellet",netForce=1)
RespPlayDud   = ptAttribResponder(4,"resp: pellet dud",netForce=1)
RespPlayBubbles   = ptAttribResponder(5,"resp: pellet bubbles",['Hi','Med','Low'],netForce=1)
RespPlaySteam   = ptAttribResponder(6,"resp: pellet steam",['Hi','Med','Low'],netForce=1)
RespPlayOrangeGlow   = ptAttribResponder(7,"resp: pellet orange glow",['Hi','Med','Low'],netForce=1)
RespPlayBoom   = ptAttribResponder(8,"resp: pellet explosion",['Hi','Med','Low'],netForce=1)
RespPlayWhiteGlow   = ptAttribResponder(9,"resp: pellet white glow",netForce=1)
RespSymbolOnN   = ptAttribResponder(10,"resp: N symbol on",statelist=symbolStates,netForce=1)
RespSymbolOffN   = ptAttribResponder(11,"resp: N symbol off",statelist=symbolStates,netForce=1)
RespSymbolOnE   = ptAttribResponder(12,"resp: E symbol on",statelist=symbolStates,netForce=1)
RespSymbolOffE   = ptAttribResponder(13,"resp: E symbol off",statelist=symbolStates,netForce=1)
RespSymbolOnS   = ptAttribResponder(14,"resp: S symbol on",statelist=symbolStates,netForce=1)
RespSymbolOffS   = ptAttribResponder(15,"resp: S symbol off",statelist=symbolStates,netForce=1)
RespSymbolOnW   = ptAttribResponder(16,"resp: W symbol on",statelist=symbolStates,netForce=1)
RespSymbolOffW   = ptAttribResponder(17,"resp: W symbol off",statelist=symbolStates,netForce=1)

respListSymbolsOn = [RespSymbolOnN,RespSymbolOnE,RespSymbolOnS,RespSymbolOnW]
respListSymbolsOff = [RespSymbolOffN,RespSymbolOffE,RespSymbolOffS,RespSymbolOffW]


# globals
gotPellet = 0
lowerCave = 0
sdlSolutions = []
chronSolutions = []
SymbolsOnSecs = 0.0

#constants
sdlSolutionNames = ["plltImagerSolutionN","plltImagerSolutionE","plltImagerSolutionS","plltImagerSolutionW"]
kLastThrowChronicle = "LastPelletBahroCaveThrow"
kSinglePlayerThrowTimeCap = 870


class PelletBahroCave(ptResponder):

    def __init__(self):
        ptResponder.__init__(self)
        self.id = 8000
        self.version = 7


    def OnFirstUpdate(self):
        pass


    def OnServerInitComplete(self):
        global gotPellet
        global lowerCave
        
        ageSDL = PtGetAgeSDL()
        ageSDL.setFlags(SDLGotPellet.value,1,1)
        ageSDL.sendToClients(SDLGotPellet.value)

        for sdl in sdlSolutionNames:
            ageSDL.setFlags(sdl,1,1)
            ageSDL.sendToClients(sdl)
            ageSDL.setNotify(self.key,sdl,0.0)
            val = ageSDL[sdl][0]
            sdlSolutions.append(val)
        chronString = self.GetPelletCaveSolution()
        #PtDebugPrint("found pellet cave solution: ",chronString)
        try:
            chronString = chronString.split(",")
            for sol in chronString:
                chronSolutions.append(int(sol))
            PtDebugPrint("found pellet cave solution: ",chronSolutions)
            PtDebugPrint("current sdl values for solution = ",sdlSolutions)
            if self.sceneobject.isLocallyOwned():
                self.ShowSymbols()
        except:
            PtDebugPrint("ERROR!  Couldn't get the solution information, symbols won't appear")

        linkmgr = ptNetLinkingMgr()
        link = linkmgr.getCurrAgeLink()
        spawnPoint = link.getSpawnPoint()
        spName = spawnPoint.getName()
        
        if spName == "LinkInPointLower":
            lowerCave = 1
            avatar = PtGetLocalAvatar()
            avatar.avatar.registerForBehaviorNotify(self.key)
            if PtIsSinglePlayerMode():
                PtDebugPrint("PelletBahroCave.OnServerInitComplete(): We are in single player mode.")
                # We are in SP mode so check if we have a pellet recipe set from our last upper cave visit.
                pelletSDL = ageSDL[SDLGotPellet.value][0]
                # Also check if we have a time for our last throw
                lastThrowEntry = ptAgeVault().findChronicleEntry(kLastThrowChronicle)
                if pelletSDL and lastThrowEntry:
                    PtDebugPrint("PelletBahroCave.OnServerInitComplete(): We visited the upper cave with a pellet before.")
                    timeSinceThrow = PtGetServerTime() - int(lastThrowEntry.getValue())
                    PtDebugPrint(f"PelletBahroCave.OnServerInitComplete(): We dropped the pellet {timeSinceThrow}s ago.")
                    if timeSinceThrow <= kSinglePlayerThrowTimeCap:
                        PtDebugPrint(f"PelletBahroCave.OnServerInitComplete(): Which is within {kSinglePlayerThrowTimeCap}s. Run responder.")
                        global gotPellet
                        gotPellet = pelletSDL
                        RespFadeInPellet.run(self.key)
                    else:
                        PtDebugPrint(f"PelletBahroCave.OnServerInitComplete(): Missed the {kSinglePlayerThrowTimeCap}s window, sorry.")
                    # Reset the SDL var so this doesn't keep re-occuring on subsequent link-ins.
                    pelletSDL = ageSDL[SDLGotPellet.value] = (0,)
        else:
            lowerCave = 0
            vault = ptVault()
            entry = vault.findChronicleEntry("GotPellet")
            if entry is not None:
                entryValue = entry.getValue()
                gotPellet = int(entryValue)
                if gotPellet != 0:
                    entry.setValue("0")
                    entry.save()
                    avatar = PtGetLocalAvatar()
                    avatar.avatar.registerForBehaviorNotify(self.key)
                    ptAgeVault().addChronicleEntry(kLastThrowChronicle, 0, str(PtGetServerTime()))
                else:
                    return
            else:
                return
            
            ageSDL.setNotify(self.key,SDLGotPellet.value,0.0)
            pelletSDL = ageSDL[SDLGotPellet.value][0]
            if pelletSDL != gotPellet:
                ageSDL[SDLGotPellet.value] = (gotPellet,)
        
            PtDebugPrint(f"PelletBahroCave.OnServerInitComplete():  SDL for pellet is now {gotPellet}")


    def OnSDLNotify(self,VARname,SDLname,playerID,tag):
        if VARname in sdlSolutionNames:
            id = sdlSolutionNames.index(VARname)
            ageSDL = PtGetAgeSDL()
            sdlSolutions[id] = ageSDL[sdlSolutionNames[id]][0]
            PtDebugPrint("PelletBahroCave.OnSDLNotify(): ",sdlSolutionNames[id]," now = ",sdlSolutions[id])


    def OnBehaviorNotify(self,type,id,state):
        PtDebugPrint(f"PelletBahroCave.OnBehaviorNotify(): {type}")
        if type == PtBehaviorTypes.kBehaviorTypeLinkIn:
            if state and not lowerCave and gotPellet != 0:
                RespFadeInPellet.run(self.key)
                cam = ptCamera()
                cam.disableFirstPersonOverride()
                cam.undoFirstPerson()
            if not state:
                avatar = PtGetLocalAvatar()
                avatar.avatar.unRegisterForBehaviorNotify(self.key)


    def OnNotify(self,state,id,events):
        global SymbolsOnSecs
        
        if (id == RespFadeInPellet.id and gotPellet):
            self.IDropUpper()
        
        if (id == RespDropPellet.id and gotPellet):
            PtDebugPrint("PelletBahroCave.OnNotify(): RespDropPellet callback, will now play FX")
            pellet = (gotPellet - 300)
            if pellet <= 0:
                if pellet <= -250:
                    RespPlaySteam.run(self.key,state="Hi")
                    RespPlayBubbles.run(self.key,state="Hi")
                elif pellet > -250 and pellet <= -150:
                    RespPlaySteam.run(self.key,state="Med")
                    RespPlayBubbles.run(self.key,state="Med")
                elif pellet > -150 and pellet <= -50:
                    RespPlaySteam.run(self.key,state="Low")
                    RespPlayBubbles.run(self.key,state="Low")
                elif pellet > -50 and pellet <= 0:
                    RespPlayDud.run(self.key)
            elif pellet > 0 and pellet <= 270:
                if pellet > 0 and pellet <= 74:
                    RespPlayOrangeGlow.run(self.key,state="Low")
                    SymbolsOnSecs = 3.0
                    PtAtTimeCallback(self.key,1.5,2)
                elif pellet > 74 and pellet <= 149:
                    RespPlayOrangeGlow.run(self.key,state="Med")
                    SymbolsOnSecs = 6.0
                    PtAtTimeCallback(self.key,1.2,2)
                elif pellet > 149 and pellet <= 209:
                    RespPlayOrangeGlow.run(self.key,state="Hi")
                    SymbolsOnSecs = 9.0
                    PtAtTimeCallback(self.key,0.9,2)
                elif pellet > 209 and pellet <= 270:
                    RespPlayWhiteGlow.run(self.key)
                    SymbolsOnSecs = 18.0
                    PtAtTimeCallback(self.key,0.5,2)
            elif pellet > 270:
                if pellet > 270 and pellet <= 295:
                    RespPlayBoom.run(self.key,state="Low")
                elif pellet > 295 and pellet <= 320:
                    RespPlayBoom.run(self.key,state="Med")
                elif pellet > 320:
                    RespPlayBoom.run(self.key,state="Hi")
            PtAtTimeCallback(self.key,0.5,1)


    def OnTimer(self,id):
        global SymbolsOnSecs
        if id == 1:
            cam = ptCamera()
            cam.enableFirstPersonOverride()
        elif id == 2:
            self.PlaySymbols(1)
            PtAtTimeCallback(self.key,SymbolsOnSecs,3)
            SymbolsOnSecs = 0
        elif id == 3:
            self.PlaySymbols(0)


    def IDropUpper(self):       
        PtDebugPrint("PelletBahroCave.IDropUpper(): Dropping pellet.")
        RespDropPellet.run(self.key,state="upper")


    def GetPelletCaveSolution(self):
        ageVault = ptAgeVault()
        ageInfoNode = ageVault.getAgeInfo()
        ageInfoChildren = ageInfoNode.getChildNodeRefList()
        for ageInfoChildRef in ageInfoChildren:
            ageInfoChild = ageInfoChildRef.getChild()
            folder = ageInfoChild.upcastToFolderNode()
            if folder and folder.getFolderName() == "AgeData":
                PtDebugPrint("Found age data folder")
                ageDataChildren = folder.getChildNodeRefList()
                for ageDataChildRef in ageDataChildren:
                    ageDataChild = ageDataChildRef.getChild()
                    chron = ageDataChild.upcastToChronicleNode()
                    if chron and chron.getName() == "PelletCaveSolution":
                        solution = chron.getValue()
                        return solution
                    else:
                        return 0


    def ShowSymbols(self):
        ageSDL = PtGetAgeSDL()
        for n, sdl in enumerate(sdlSolutions):
            if sdlSolutions[n] != chronSolutions[n]:
                newVal = chronSolutions[n]
                ageSDL[sdlSolutionNames[n]] = (newVal,)
                sdlSolutions[n] = newVal
        PtDebugPrint("SDL solutions list now = ",sdlSolutions)


    def PlaySymbols(self,state):
        for n, sdl in enumerate(sdlSolutions):
            symstate = symbolStates[sdl]
            if state:
                respListSymbolsOn[n].run(self.key,state=symstate)
            else:
                respListSymbolsOff[n].run(self.key,state=symstate)
