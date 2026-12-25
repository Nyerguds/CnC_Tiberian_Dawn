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

/* $Header$ */
/***********************************************************************************************
 ***             C O N F I D E N T I A L  ---  W E S T W O O D   S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : EXPAND.CPP                                                   *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 11/03/95                                                     *
 *                                                                                             *
 *                  Last Update : November 3, 1995 [JLB]                                       *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "function.h"

#ifdef NEWMENU

bool Expansion_Present(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool Expansion_Present(void)");
#endif
	CCFileClass file("EXPAND.DAT");

	return(file.Is_Available());
}




class EListClass : public ListClass
{
	public:
		EListClass(int id, int x, int y, int w, int h, TextPrintType flags, void const * up, void const * down) :
			ListClass(id, x, y, w, h, flags, up, down) {};

	protected:
		virtual void Draw_Entry(int index, int x, int y, int width, int selected);
};


void EListClass::Draw_Entry(int index, int x, int y, int width, int selected)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void EListClass::Draw_Entry(int index, int x, int y, int width, int selected)");
#endif
	if (TextFlags & TPF_6PT_GRAD) {
		TextPrintType flags = TextFlags;

		if (selected) {
			flags = flags | TPF_BRIGHT_COLOR;
			LogicPage->Fill_Rect (x, y, x + width - 1, y + LineHeight - 1, CC_GREEN_SHADOW);
		} else {
			if (!(flags & TPF_USE_GRAD_PAL)) {
				flags = flags | TPF_MEDIUM_COLOR;
			}
		}

		Conquer_Clip_Text_Print(List[index]+sizeof(int)*2, x, y, CC_GREEN, TBLACK, flags, width, Tabs);

	} else {
		Conquer_Clip_Text_Print(List[index]+sizeof(int)*2, x, y, (selected ? BLUE : WHITE), TBLACK, TextFlags, width, Tabs);
	}
}

void Add_List_Items(EListClass * list, ScenarioPlayerType player, int start, int end, int skipstart, int skipend) {
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void Add_List_Items(EListClass * list, ScenarioPlayerType player, int start, int end, int skipstart, int skipend)");
#endif
	/*
	**	Add in all the expansion scenarios.
	*/
	char * inibuffer = (char*)_ShapeBuffer;
	int startindex = MIN(start, end);
	int endindex = MAX(start, end);
	int startskip = MIN(skipstart, skipend);
	int endskip = MAX(skipstart, skipend);
	int index;
	// Nyerguds's TUC Quick Fix Patch v1.03: newmissions-max (enhanced)
	CCDebugString ("C&C95 - Scanning for addon missions; side %d, range %d-%d, excluding %d-%d.\n", (int)player, start, end, startskip, endskip);
	for (index = startindex; index <= endindex; index++) {
		if (index >= startskip && index <= endskip) {
			continue;
		}

		char namebuffer[128];
		CCFileClass file;

		Set_Scenario_Name(namebuffer, index, player, SCEN_DIR_EAST, SCEN_VAR_A);
		strcat(namebuffer, ".INI");
		file.Set_Name(namebuffer);
		
		if (!file.Is_Available()) {
			continue;
		}
		// Nyerguds's C&C Patch Project v1.04: Fix mission ini file without line end.
		// Compensate for ini system not handling files not ending on a line break.
		// Also, expanded this to fuil size to get rid of the silly restriction that
		// the [Basic] section needs to be at the start of the file.
		memset(inibuffer, '\0', _ShapeBufferSize);
		long iniSize = file.Read(inibuffer, _ShapeBufferSize-3);
		long len = MIN(iniSize, (long)strlen(inibuffer));
		long end = MIN(len, _ShapeBufferSize-3);
		inibuffer[end] = '\r';
		inibuffer[end+1] = '\n';
		inibuffer[end+2] = '\0';

		char prebuffer[10];
		WWGetPrivateProfileString("Basic", "Prefix", "", prebuffer, sizeof(prebuffer), inibuffer);
		if (prebuffer[0] == '\0') {
			WWGetPrivateProfileString("Basic", "Player", "GoodGuy", namebuffer, sizeof(namebuffer), inibuffer);
			HousesType house = HouseTypeClass::From_Name(namebuffer);
			HouseTypeClass housetype = HouseTypeClass::As_Reference(house);
			int name = housetype.ShortName;
			const char* prefix = name ? Text_String(name) : housetype.Suffix;
			strncpy(&prebuffer[0], prefix, (sizeof(prebuffer)) - 1);
		}
		prebuffer[(sizeof(prebuffer)) - 1] = '\0';

		WWGetPrivateProfileString("Basic", "Name", "x", namebuffer, sizeof(namebuffer), inibuffer);
		char * data = new char [sizeof(int)*2 + sizeof(prebuffer) + sizeof(namebuffer)];
		*((int*)&data[0]) = index;
		*((int*)&data[sizeof(int)]) = player;
		strcpy(&data[sizeof(int)*2], prebuffer);
		strcat(&data[sizeof(int)*2], ": ");
		strcat(&data[sizeof(int)*2], namebuffer);
		list->Add_Item(data);
	}
}

bool Expansion_Dialog(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool Expansion_Dialog(void)");
#endif
	int factor			= Get_Resolution_Factor();
	int	option_width 	= 236 * factor;
	int	option_height	= 162 * factor;
	int	option_x			= (SeenBuff.Get_Width() - option_width) /2;
	int	option_y			= (200*factor - option_height) /2;

	GadgetClass * buttons = NULL;

	void const *up_button;
	void const *down_button;

	if (InMainLoop) {
		up_button = Hires_Retrieve("BTN-UP.SHP");
		down_button = Hires_Retrieve("BTN-DN.SHP");
	} else {
		up_button = Hires_Retrieve("BTN-UP2.SHP");
		down_button = Hires_Retrieve("BTN-DN2.SHP");
	}

	TextButtonClass ok(200, TXT_OK, TPF_6PT_GRAD|TPF_NOSHADOW, option_x+25*factor, option_y+option_height-15*factor);
	TextButtonClass cancel(201, TXT_CANCEL, TPF_6PT_GRAD|TPF_NOSHADOW, option_x+option_width-50*factor, option_y+option_height-15*factor);
	EListClass list(202, option_x+10*factor, option_y+20*factor, option_width-20*factor, option_height-40*factor, TPF_6PT_GRAD|TPF_NOSHADOW, up_button, down_button);

	buttons = &ok;
	cancel.Add(*buttons);
	list.Add(*buttons);

	/*
	**	Add in all the expansion scenarios.
	*/
	Add_List_Items(&list, SCEN_PLAYER_GDI, 20, 99, BONUS_GDI_FIRST, BONUS_GDI_LAST);
	Add_List_Items(&list, SCEN_PLAYER_NOD, 20, 99, BONUS_NOD_FIRST, BONUS_NOD_LAST);
	Add_List_Items(&list, SCEN_PLAYER_JP, 20, 99, 0, 0);

	Set_Logic_Page(SeenBuff);
	bool recalc = true;
	bool display = true;
	bool process = true;
	bool okval = true;
	while (process) {

		Call_Back();

		/*
		** If we have just received input focus again after running in the background then
		** we need to redraw.
		*/
		if (AllSurfaces.SurfacesRestored) {
			AllSurfaces.SurfacesRestored=FALSE;
			display=TRUE;
		}

		if (display) {
			display = false;

			Hide_Mouse();

			/*
			**	Load the background picture.
			*/
			Load_Title_Screen("HTITLE.PCX", &HidPage, Palette);
			HidPage.Blit(SeenBuff);

			Dialog_Box(option_x, option_y, option_width, option_height);
			Draw_Caption(TXT_MISSION_DESCRIPTION, option_x, option_y, option_width);
			buttons->Draw_All();
			Show_Mouse();
		}

		KeyNumType input = buttons->Input();
		const char* item = NULL;
		switch (input) {
			case KN_RETURN:
			case 200|KN_BUTTON:
				if (list.Count()) {
					item = list.Current_Item();
					ScenPlayer = (ScenarioPlayerType)*(int *)(item + sizeof(int));
					ScenDir = SCEN_DIR_EAST;
					Whom = HOUSE_GOOD;
					Scenario = *(int *)item;
					process = false;
					okval = true;
					break;
				}
			case KN_ESC:
			case 201|KN_BUTTON:
				ScenPlayer = SCEN_PLAYER_GDI;
				ScenDir = SCEN_DIR_EAST;
				Whom = HOUSE_GOOD;
				Scenario = 0;
				process = false;
				okval = false;
				break;

			default:
				break;
		}
	}

	/*
	**	Free up the allocations for the text lines in the list box.
	*/
	for (int index = 0; index < list.Count(); index++) {
		delete [] (char *)list.Get_Item(index);
	}

	return(okval);
}

#ifdef BONUS_MISSIONS

/***********************************************************************************************
 * Bonus_Dialog -- Asks the user which bonus mission he wants to play                          *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    Nothing                                                                           *
 *                                                                                             *
 * OUTPUT:   Nothing                                                                           *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    3/26/97 11:07AM ST : Created                                                             *
 *=============================================================================================*/
bool Bonus_Dialog(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool Bonus_Dialog(void)");
#endif
	int factor			= Get_Resolution_Factor();

	int	option_width 	= 236 * factor;
	int	option_height	= 162 * factor;
	int	option_x			= (SeenBuff.Get_Width() - option_width) /2;
	int	option_y			= (200*factor - option_height) /2;

	GadgetClass * buttons = NULL;

	void const *up_button;
	void const *down_button;

	if (InMainLoop){
		up_button = Hires_Retrieve("BTN-UP.SHP");
		down_button = Hires_Retrieve("BTN-DN.SHP");
	}else{
		up_button = Hires_Retrieve("BTN-UP2.SHP");
		down_button = Hires_Retrieve("BTN-DN2.SHP");
	}

	TextButtonClass ok(200, TXT_OK, TPF_6PT_GRAD|TPF_NOSHADOW, option_x+25*factor, option_y+option_height-15*factor);
	TextButtonClass cancel(201, TXT_CANCEL, TPF_6PT_GRAD|TPF_NOSHADOW, option_x+option_width-50*factor, option_y+option_height-15*factor);
	EListClass list(202, option_x+10*factor, option_y+20*factor, option_width-20*factor, option_height-40*factor, TPF_6PT_GRAD|TPF_NOSHADOW, up_button, down_button);

	buttons = &ok;
	cancel.Add(*buttons);
	list.Add(*buttons);


	/*
	**	Add in all the expansion scenarios.
	*/
	char * sbuffer = (char*)_ShapeBuffer;
	int gdi_scen_names[3]={
		TXT_BONUS_MISSION_1,
		TXT_BONUS_MISSION_2,
		TXT_BONUS_MISSION_3
	};

	int nod_scen_names[2]={
		TXT_BONUS_MISSION_4,
		TXT_BONUS_MISSION_5
	};

	int nameindex = 0;
	int index;
	for (index = BONUS_GDI_FIRST; index <= BONUS_GDI_LAST; index++) {
		char buffer[128];
		CCFileClass file;

		Set_Scenario_Name(buffer, index, SCEN_PLAYER_GDI, SCEN_DIR_EAST, SCEN_VAR_A);
		strcat(buffer, ".INI");
		file.Set_Name(buffer);
		if (file.Is_Available()) {
			memcpy (buffer, Text_String (gdi_scen_names[nameindex]), 1+strlen(Text_String (gdi_scen_names[nameindex])));
			char * data = new char [sizeof(int)*2+sizeof(buffer)];
			*((int*)&data[0]) = index;
			*((int*)&data[sizeof(int)]) = SCEN_PLAYER_GDI;
			strcpy(&data[sizeof(int)*2], "GDI: ");
			strcat(&data[sizeof(int)*2], buffer);
			list.Add_Item(data);
		}
		nameindex++;
	}
	nameindex = 0;
	for (index = BONUS_NOD_FIRST; index <= BONUS_NOD_LAST; index++) {
		char buffer[128];
		CCFileClass file;

		Set_Scenario_Name(buffer, index, SCEN_PLAYER_NOD, SCEN_DIR_EAST, SCEN_VAR_A);
		strcat(buffer, ".INI");
		file.Set_Name(buffer);
		if (file.Is_Available()) {
			memcpy (buffer, Text_String (nod_scen_names[nameindex]), 1+strlen(Text_String (nod_scen_names[nameindex])));
			char * data = new char [sizeof(int)*2+sizeof(buffer)];
			*((int*)&data[0]) = index;
			*((int*)&data[sizeof(int)]) = SCEN_PLAYER_NOD;
			strcpy(&data[sizeof(int)*2], "NOD: ");
			strcat(&data[sizeof(int)*2], buffer);
			list.Add_Item(data);
		}
		nameindex++;
	}

	Set_Logic_Page(SeenBuff);
	bool recalc = true;
	bool display = true;
	bool process = true;
	bool okval = true;
	while (process) {

		Call_Back();

		/*
		** If we have just received input focus again after running in the background then
		** we need to redraw.
		*/
		if (AllSurfaces.SurfacesRestored){
			AllSurfaces.SurfacesRestored=FALSE;
			display=TRUE;
		}

		if (display) {
			display = false;

			Hide_Mouse();

			/*
			**	Load the background picture.
			*/
			Load_Title_Screen("HTITLE.PCX", &HidPage, Palette);
			HidPage.Blit(SeenBuff);

			Dialog_Box(option_x, option_y, option_width, option_height);
			Draw_Caption(TXT_BONUS_MISSIONS, option_x, option_y, option_width);
			buttons->Draw_All();
			Show_Mouse();
		}

		KeyNumType input = buttons->Input();
		const char* item = NULL;
		switch (input) {
			case KN_RETURN:
			case 200|KN_BUTTON:
				if (list.Count()) {
					item = list.Current_Item();
					ScenPlayer = (ScenarioPlayerType)*(int *)(item + sizeof(int));
					ScenDir = SCEN_DIR_EAST;
					Whom = HOUSE_GOOD;
					Scenario = *(int *)item;
					process = false;
					okval = true;
					break;
				}
			case KN_ESC:
			case 201|KN_BUTTON:
				ScenPlayer = SCEN_PLAYER_GDI;
				ScenDir = SCEN_DIR_EAST;
				Whom = HOUSE_GOOD;
				Scenario = 0;
				process = false;
				okval = false;
				break;

			default:
				break;
		}
	}

	/*
	**	Free up the allocations for the text lines in the list box.
	*/
	for (index = 0; index < list.Count(); index++) {
		delete [] (char *)list.Get_Item(index);
	}

	return(okval);
}
#endif // BONUS_MISSIONS

#endif // NEWMENU
