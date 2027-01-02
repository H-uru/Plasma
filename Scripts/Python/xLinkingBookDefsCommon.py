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

from abc import ABC, abstractmethod
from dataclasses import dataclass
from enum import Enum
from typing import *

#############
# Constants #
#############

# Relto Book
kYeeshaBookShareID = 0
kYeeshaBookLinkID = 1
YeeshaBookSizeWidth = 0.75
YeeshaBookSizeHeight = 1.0
xYeeshaBookBase = '<font size=10><cover src="xYeeshaBookCover*1#0.hsm">\
<img src="xYeeshaBookBorder*1#0.hsm" pos=0,0 blend=alpha>\
<img src="xBookSharePage512VSquish*1#0.hsm" pos=0,0 link=0>\
<pb>\
<img src="xYeeshaBookLinkPanel*1#0.hsm" align=center link=1 blend=alpha>\
<img src="xYeeshaBookStampSquare*1#0.hsm" pos=140,255 resize=no blend=alpha>'
xYeeshaBookNoShare = '<font size=10><cover src="xYeeshaBookCover*1#0.hsm">\
<img src="xYeeshaBookBorder*1#0.hsm" pos=0,0 blend=alpha>\
<pb>\
<img src="xYeeshaBookLinkPanel*1#0.hsm" align=center link=1 blend=alpha>\
<img src="xYeeshaBookStampSquare*1#0.hsm" pos=140,255 resize=no blend=alpha>'
xYeeshaBookBroke = '<font size=10><cover src="xYeeshaBookCover*1#0.hsm">\
<img src="xYeeshaBookBorder*1#0.hsm" pos=0,0 blend=alpha>\
<pb>\
<img src="xLinkPanelBlackVoid*1#0.hsm" align=center link=1 blend=alpha>\
<img src="xYeeshaBookStampSquare*1#0.hsm" pos=140,255 resize=no blend=alpha>'

# Other Book Constants
kBookMarkID = 0
JCBookMark = f'<img src="xBookJourneyClothBookmark*1#0.hsm" pos=120,0 resize=yes blend=alpha link={kBookMarkID}><pb><pb>'
SCBookMark = f'<img src="xBookSaveClothBookmark*1#0.hsm" pos=120,0 resize=yes blend=alpha link={kBookMarkID}><pb><pb>'
kShareBookLinkID = 1
kShareBookDeleteID = 2
ShareBook = f'<img src="xBookSharePage512*1#0.hsm" pos=0,0 blend=alpha><img src="xBookShareSymbolOnly*1#0.hsm" pos=128,128 blend=alpha link={kShareBookLinkID}>'
kFirstLinkPanelID = 100

class DRCStampType(Enum):
    NoStamp = ""
    Stamp1 = "xDRCBookRubberStamp*1#0.hsm"
    Stamp2 = "xDRCBookRubberStamp2*1#0.hsm"

class DRCStampPosition(Enum):
    MidTop = "125,120"
    Top = "190,60"
    Center = "220,240"

class DeleteBookmarkType(Enum):
    NoBookmark = ""
    Rough = f'<img src="xBookmarkDniZero*1#0.hsm" pos=15,0 blend=alpha link={kShareBookDeleteID}>'
    Fine = f'<img src="xBookmarkDniZero2*1#0.hsm" pos=20,0 blend=alpha link={kShareBookDeleteID}>'

######################
# Helper dataclasses #
######################

@dataclass
class LinkDefinition(ABC):
    linkPanel: str = "xLinkPanelBlackVoid*1#0.hsm"
    GUI: ClassVar[str] = "BkBook"

    @abstractmethod
    def getMarkup(self) -> str:
        ...

@dataclass
class LinkingBook(LinkDefinition):
    sharable: bool = False
    width: float = 1.0
    height: float = 1.0
    cover: str = ""
    drcStamp: DRCStampType = DRCStampType.NoStamp
    drcStampPos: DRCStampPosition = DRCStampPosition.MidTop
    yeeshaStamp: bool = False
    # for the Chiso book, overrides DRC stamp
    fanAgeNote: bool = False
    deleteBookmark: DeleteBookmarkType = DeleteBookmarkType.NoBookmark
    # for the dual-panel Cleft book hackery
    panelOnRight: bool = True
    disabled: bool = False

    def getDRCStampMarkup(self):
        if self.fanAgeNote:
            return '<img src="xFanAgeStamp02*1#0.hsm" pos=0,0 resize=no blend=alpha>'
        if self.drcStamp == DRCStampType.NoStamp:
            return ''
        return f'<img src="{self.drcStamp.value}" pos={self.drcStampPos.value} blend=alpha>'

    def getMarkup(self, bookmark="", stamp="", share="", forceYeeshaStamp = False):
        cover = f'<cover src="{self.cover}">' if self.cover else ""
        yeeshaStamp = (
            '<img src="xYeeshaBookStampVSquish*1#0.hsm" pos=140,255 resize=no blend=alpha>'
            if self.yeeshaStamp or forceYeeshaStamp else ''
        )
        return (
            f'{cover}<font size=10>{bookmark}{stamp}'
            f'{share if self.sharable and share else ""}{self.deleteBookmark.value}'
            f'{"<pb>" if self.panelOnRight else ""}'
            f'<img src="{self.linkPanel}" align=center blend=alpha {"" if self.disabled else f"link={kFirstLinkPanelID}"}>'
            f'{yeeshaStamp}'
        )

@dataclass
class BahroStone(LinkDefinition):
    GUI: ClassVar[str] = "bkBahroRockBook"

    def getMarkup(self, share: bool = False):
        shareMarkup = f'<img src="xBahroYeeshaShare*1#0.hsm" pos=0,0 blend=alpha link={kShareBookLinkID}>' if share else ''
        return f'<font size=10>{shareMarkup}<pb><img opacity=0.7 src="{self.linkPanel}" align=center link={kFirstLinkPanelID} blend=alpha>'

@dataclass
class LinkPage(LinkDefinition):
    # for the dual-panel Cleft book hackery
    doublePageBreak: bool = True

    def getMarkup(self, linkId: Optional[int] = None):
        link = f'link={linkId}' if linkId is not None else ''
        return f'<pb>{"<pb>" if self.doublePageBreak else ""}<img src="{self.linkPanel}" align=center blend=alpha {link}>'

