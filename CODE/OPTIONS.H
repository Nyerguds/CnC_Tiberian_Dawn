/*
**	Command & Conquer(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

/* $Header:   F:\projects\c&c\vcs\code\options.h_v   2.18   16 Oct 1995 16:46:20   JOE_BOSTIC  $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : OPTIONS.H                                                    *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : June 8, 1994                                                 *
 *                                                                                             *
 *                  Last Update : June 8, 1994   [JLB]                                         *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#ifndef OPTIONS_H
#define OPTIONS_H

class OptionsClass {
	public:
		enum {
			MAX_SCROLL_SETTING=7,
			MAX_SPEED_SETTING=7
		};

		OptionsClass(void);

		void One_Time(void);
		void Process(void);

		void Fixup_Palette(void) const;
		void Set_Shuffle(int on);
		void Set_Repeat(int on);
		void Set_Score_Volume(int volume);
		void Set_Sound_Volume(int volume, int feedback);
		void Set_Brightness(int brightness);
		int Get_Brightness(void) const;
		void Set_Color(int color);
		int Get_Color(void) const;
		void Set_Contrast(int contrast);
		int Get_Contrast(void) const;
		void Set_Tint(int tint);
		int Get_Tint(void) const;
		int Normalize_Delay(int delay) const;
		int Normalize_Sound(int volume) const;

		/*
		** File I/O routines
		*/
		void Load_Settings(void);
		void Save_Settings(void);

		void Set(void);

		/*
		**	This is actually the delay between game frames expressed as 1/60 of
		**	a second. The default value is 4 (1/15 second).
		*/
		unsigned int GameSpeed;

		int ScrollRate;	// Distance to scroll.
		unsigned char Brightness;
		unsigned char Volume;		// Volume for sound effects.
		unsigned char ScoreVolume;	// Volume for scores.
		unsigned char Contrast;		// Value
		unsigned char Color;			// Saturation
		unsigned char Tint;			// Hue
		unsigned AutoScroll:1;		// Does map autoscroll?
		unsigned IsScoreRepeat:1;	// Score should repeat?
		unsigned IsScoreShuffle:1;	// Score list should shuffle?
		unsigned IsDeathAnnounce:1;// Announce enemy deaths?
		unsigned IsFreeScroll:1;	// Allow free direction scrolling?
		// Nyerguds's C&C Patch Project v1.04: New game options.
		unsigned NoPowerBuildToolTips:1;	// Don't add extra power info on building tooltips?
		unsigned NoNodSceneMusic:1;	// Don't use Nod-specific sore and map music?
		unsigned NoScreenshotMessage:1;	// Don't show a message when taking a screenshot?
		unsigned NoLauncherPopup:1;	// Don't pop up the rocket launcher's turret in Attack mode?
		unsigned NoTurretRecoil:1;	// Don't show recoil on turrets?
		unsigned NodCollectathon:1;	// Enable Nod campaign crate collecting to unlock the nuke.
		unsigned NoRepairAnnounce:1;	// Don't announce whenever a player starts repairing something?
		unsigned NoSmartAirstrikes:1;	// Don't use smarter airstrike logic.
		unsigned NoRangeIndicator:1;	// Don't indicate when targets are in or out of range.
#ifdef MOUSE_PANNING
		unsigned ShowPanScrollLine:1;	// Show a green line from the clicked origin when middle mouse click scrolling?
		unsigned int PanScrollRate;	// Multiplier for middle mouse click scrolling.
		unsigned PanScrollMiddle:1;	// Pan scroll with the middle mouse button instead of the right mouse button?
#endif
		unsigned NoLastBuiltIndicator:1; // Don't draw an indicator frame on the build cameo of the current default construction option.
		unsigned NoServiceDoneVoice:1; // Don't play a signal when a helicopter finished reloading.
		unsigned NoServiceDoneBeep:1; // Don't play a signal when a helicopter finished reloading.

	protected:

		void Adjust_Palette(void *oldpal, void *newpal, unsigned char brightness, unsigned char color, unsigned char tint, unsigned char contrast) const;

	private:
};


#endif
