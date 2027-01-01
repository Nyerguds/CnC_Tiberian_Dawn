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

/* $Header:   F:\projects\c&c\vcs\code\display.cpv   2.16   16 Oct 1995 16:48:24   JOE_BOSTIC  $ */
/***********************************************************************************************
 ***             C O N F I D E N T I A L  ---  W E S T W O O D   S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : DISPLAY.CPP                                                  *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : September 10, 1993                                           *
 *                                                                                             *
 *                  Last Update : August 24, 1995 [JLB]                                        *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   DisplayClass::AI -- Handles the maintenance tasks for the map display.                    *
 *   DisplayClass::Calculated_Cell -- Fetch a map cell based on specified method.              *
 *   DisplayClass::Cell_Object -- Determines what has been clicked on.                         *
 *   DisplayClass::Cell_Shadow   -- Determine what shadow icon to use for the cell.            *
 *   DisplayClass::Click_Cell_Calc -- Determines cell from screen X & Y.                       *
 *   DisplayClass::Coord_To_Pixel -- Determines X and Y pixel coordinates.                     *
 *   DisplayClass::Cursor_Mark -- Set or resets the cursor display flag bits.                  *
 *   DisplayClass::DisplayClass -- Default constructor for display class.                      *
 *   DisplayClass::Draw_It -- Draws the tactical map.                                          *
 *   DisplayClass::Flag_To_Redraw -- Flags the display so that it will be redrawn as soon as po*
 *   DisplayClass::Get_Occupy_Dimensions -- computes width & height of the given occupy list   *
 *   DisplayClass::Init_Clear -- Clears the display to a known state.                          *
 *   DisplayClass::Init_IO -- Creates the map's button list                                    *
 *   DisplayClass::Init_Theater -- Theater-specific initialization                             *
 *   DisplayClass::Map_Cell -- Mark specified cell as having been mapped.                      *
 *   DisplayClass::Mouse_Left_Held -- Handles the left button held down.                       *
 *   DisplayClass::Mouse_Left_Press -- Handles the left mouse button press.                    *
 *   DisplayClass::Mouse_Left_Release -- Handles the left mouse button release.                *
 *   DisplayClass::Mouse_Left_Up -- Handles the left mouse "cruising" over the map.            *
 *   DisplayClass::Mouse_Right_Press -- Handles the right mouse button press.                  *
 *   DisplayClass::Next_Object -- Searches for next object on display.                         *
 *   DisplayClass::One_Time -- Performs any special one time initializations.                  *
 *   DisplayClass::Passes_Proximity_Check -- Determines if building placement is near friendly *
 *   DisplayClass::Pixel_To_Coord -- converts screen coord to COORDINATE                       *
 *   DisplayClass::Read_INI -- Reads map control data from INI file.                           *
 *   DisplayClass::Redraw_Icons -- Draws all terrain icons necessary.                          *
 *   DisplayClass::Redraw_Shadow -- Draw the shadow overlay.                                   *
 *   DisplayClass::Refresh_Band -- Causes all cells under the rubber band to be redrawn.       *
 *   DisplayClass::Refresh_Cells -- Redraws all cells in list.                                 *
 *   DisplayClass::Remove -- Removes a game object from the rendering system.                  *
 *   DisplayClass::Repair_Mode_Control -- Controls the repair mode.                            *
 *   DisplayClass::Scroll_Map -- Scroll the tactical map in desired direction.                 *
 *   DisplayClass::Select_These -- All selectable objects in region are selected.              *
 *   DisplayClass::Sell_Mode_Control -- Controls the sell mode.                                *
 *   DisplayClass::Set_Cursor_Pos -- Controls the display and animation of the tac cursor.     *
 *   DisplayClass::Set_Cursor_Shape -- Changes the shape of the terrain square cursor.         *
 *   DisplayClass::Set_View_Dimensions -- Sets the tactical display screen coordinates.        *
 *   DisplayClass::Submit -- Adds a game object to the map rendering system.                   *
 *   DisplayClass::TacticalClass::Action -- Processes input for the tactical map.              *
 *   DisplayClass::Text_Overlap_List -- Creates cell overlap list for specified text string.   *
 *   DisplayClass::Write_INI -- Writes map data into INI file.                                 *
 *   DisplayClass::Set_Tactical_Position -- Sets the tactical view position.                   *
 *   DisplayClass::Center_Map -- Centers the map about the currently selected objects          *
 *   DisplayClass::Prev_Object -- Searches for the previous object on the map.                 *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */
#include	"function.h"

/*
**	These layer control elements are used to group the displayable objects
**	so that proper overlap can be obtained.
*/
LayerClass DisplayClass::Layer[LAYER_COUNT];

/*
** Fading tables
*/
unsigned char DisplayClass::FadingBrighten[256]; // Radar brightening
unsigned char DisplayClass::FadingShade[256]; // Aircraft shadow + stealth effect
unsigned char DisplayClass::FadingLight[256]; // 'blushing' color for targeted objects flashing
#ifdef NYERPATCH_OBSOLETE
unsigned char DisplayClass::RemapTables[HOUSE_COUNT][3][256];
#endif
unsigned char DisplayClass::FadingGreen[256]; // Map editor passable + radar tiberium graphics modifier
unsigned char DisplayClass::FadingYellow[256]; // Map editor mostly passable
unsigned char DisplayClass::FadingRed[256]; // Map editor impassable
unsigned char DisplayClass::TranslucentTable[(MAGIC_COL_COUNT+1)*256]; // Default translucent colors table set for animations
unsigned char DisplayClass::WhiteTranslucentTable[(1+1)*256]; // Special brightening translucent color table for animations (targeting flash)
unsigned char DisplayClass::MouseTranslucentTable[(4+1)*256]; // Translucent colors table for mouse cursor?
unsigned char DisplayClass::SmokeTranslucentTable[(SMOKE_COL_COUNT+1)*256]; // Smoke translucency
void const * DisplayClass::TransIconset; // Pointer for ground hashing icons set (building placement)
unsigned char DisplayClass::UnitShadow[(USHADOW_COL_COUNT+1)*256]; // translucent table for unit shadow
unsigned char DisplayClass::SpecialGhost[2*256]; // Supposed to be "for aircraft and bullets", but I don't think it's used.
void const * DisplayClass::ShadowShapes; // Pointer for map shroud shape
unsigned char DisplayClass::ShadowTrans[(SHADOW_COL_COUNT+1)*256]; // Fade to black around map shroud

unsigned char * const DisplayClass::TranslucencyTables[TRANS_COUNT] = {
	DisplayClass::TranslucentTable,       // TRANS_ANIM
	DisplayClass::WhiteTranslucentTable,  // TRANS_WHITE
	DisplayClass::MouseTranslucentTable,  // TRANS_MOUSE
	DisplayClass::SmokeTranslucentTable,  // TRANS_SMOKE
	DisplayClass::UnitShadow,             // TRANS_UNITS
	DisplayClass::SpecialGhost,           // TRANS_GHOST
	DisplayClass::ShadowTrans,            // TRANS_SHADOW
};

/*
** Bit array of cell redraw flags
*/
BooleanVectorClass DisplayClass::CellRedraw;

/*
** The main button that intercepts user input to the map
*/
DisplayClass::TacticalClass DisplayClass::TacButton;

static int const TEX_X = 0;
static int const TEX_Y = 6;
static int const TEX_W = 14;

extern MixFileClass *TheaterIcons;

/***********************************************************************************************
 * DisplayClass::DisplayClass -- Default constructor for display class.                        *
 *                                                                                             *
 *    This constructor for the display class just initializes some of the display settings.    *
 *    Most settings are initialized with the correct values at the time that the Init function *
 *    is called. There are some cases where default values are wise and this routine fills     *
 *    those particular ones in.                                                                *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/06/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
DisplayClass::DisplayClass(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("DisplayClass::DisplayClass(void)");
#endif
	TacticalCoord = 0;
	ShadowShapes = 0;
	TransIconset = 0;
	ZoneCell = 0;
	ZoneOffset = 0;
	CursorSize = 0;
	ProximityCheck = false;
	ProximityStealth = false;
	PendingObjectPtr = 0;
	PendingObject = 0;
	PendingHouse = HOUSE_NONE;
	IsRepairMode = false;
	TargetingMode = SPC_NONE;
	IsToRedraw = true;
	IsRubberBand = false;
	IsTentative = false;
	IsSellMode = false;
	LastClickTick = -1;
#ifdef MOUSE_PANNING
	IsPanDrag = false;
	IsTentativePan = false;
#endif
}


/***********************************************************************************************
 * DisplayClass::One_Time -- Performs any special one time initializations.                    *
 *                                                                                             *
 *    This routine is called from the game initialization process. It is to perform any one    *
 *    time initializations necessary for the map display system. It allocates the staging      *
 *    buffer needed for the radar map.                                                         *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This routine must be called ONCE and only once.                                 *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *   05/31/1994 JLB : Handles layer system now.                                                *
 *   06/02/1994 JLB : Takes care of misc display tables and data allocation.                   *
 *=============================================================================================*/
void DisplayClass::One_Time(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::One_Time(void)");
#endif
	Set_View_Dimensions(0, Map.Get_Tab_Height());

	MapClass::One_Time();

	/*
	** Init the CellRedraw bit array.  Do not do this in the constructor, since the
	** BooleanVector may not have been constructed yet.
	*/
	CellRedraw.Resize(MAP_CELL_TOTAL);

	for (LayerType layer = LAYER_FIRST; layer < LAYER_COUNT; layer++) {
		Layer[layer].One_Time();
	}

	/*
	**	Load the generic transparent icon set.
	*/
	TransIconset = MixFileClass::Retrieve("TRANS.ICN");

	ShadowShapes = MixFileClass::Retrieve("SHADOW.SHP");

	Set_View_Dimensions(0, Map.Get_Tab_Height());

#ifdef NYERPATCH_OBSOLETE
	// MM 20250701: Disabled; this is not used anywhere at all, except in
	// the "IsAlternate" code for animations, which just always uses the same
	// HOUSE_GOOD, table 0, which is a table that does nothing. And nothing
	// actually ever enables the "IsAlternate" state for animations anyway.
	/*
	**	Allocate and initialize the remap tables needed for each "house".
	*/
	HousesType	hindex;
	int	fade;

	for (fade = 0; fade < 3; fade++) {
		for (hindex = HOUSE_FIRST; hindex < HOUSE_COUNT; hindex++) {
			int	color;

			switch (fade) {
				case 0:
					for (color = 0; color < 256; color++) {
						RemapTables[hindex][fade][color] = color;
					}
					break;

				case 1:
					Mem_Copy(FadingLight, RemapTables[hindex][fade], 256);
					break;

				case 2:
					Mem_Copy(FadingShade, RemapTables[hindex][fade], 256);
					break;
			}
			Mem_Copy(&RemapTables[hindex][fade][((int)hindex+11)*16], &RemapTables[hindex][fade][(0+11)*16], 16);
		}
	}
#endif
}


/***********************************************************************************************
 * DisplayClass::After_Init -- Reinitializes UI values after savegame load.                    *
 *                                                                                             *
 * This routine resets resolution-related values in case a savegame was created in a           *
 * different game resolution, and this might affect the user interface.                        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/12/2026 MM  : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::After_Init(void) {
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::After_Init(void)");
#endif
	MapClass::After_Init();
	Set_View_Dimensions(TacPixelX, TacPixelY);
}


/***********************************************************************************************
 * DisplayClass::Init_Clear -- clears the display to a known state                             *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      none.                                                                                  *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      none.                                                                                  *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/17/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Init_Clear(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Init_Clear(void)");
#endif
	MapClass::Init_Clear();

	/*
	** Clear any object being placed
	*/
	PendingObjectPtr = 0;
	PendingObject = 0;
	PendingHouse = HOUSE_NONE;
	CursorSize = 0;
	TargetingMode = SPC_NONE;
	IsRepairMode = false;
	IsRubberBand = false;
	LastClickTick = -1;
	IsTentative = false;
	IsSellMode = false;
#ifdef MOUSE_PANNING
	IsPanDrag = false;
	IsTentativePan = false;
#endif

	/*
	** Empty all the display's layers
	*/
	for (LayerType layer = LAYER_FIRST; layer < LAYER_COUNT; layer++) {
		Layer[layer].Init();
	}
}


/***********************************************************************************************
 * DisplayClass::Init_IO -- clears & re-builds the map's button list                           *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      none.                                                                                  *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      none.                                                                                  *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/17/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Init_IO(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Init_IO(void)");
#endif
	MapClass::Init_IO();

	/*
	** Re-attach our buttons to the main map button list, only in non-edit mode.
	*/
	if (!Debug_Map) {
		TacButton.Zap();
		Add_A_Button(TacButton);
	}
}


/***********************************************************************************************
 * DisplayClass::Init_Theater -- Performs theater-specific initialization (mixfiles, etc)      *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      theater         new theater                                                            *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      none.                                                                                  *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/17/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Init_Theater(TheaterType theater)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Init_Theater(TheaterType theater)");
#endif
	char			fullname[16];
	char			iconname[16];
	unsigned char colorpal[768];
#ifdef FADING_GENERATE
	static TLucentType const MouseCols[4] = {
		{BLACK, BLACK, 110, 0},
		{WHITE, WHITE, 110, 0},
		{LTGREY, LTGREY, 110, 0},
		{DKGREY, DKGREY, 110, 0}
	};
	static TLucentType const MagicCols[MAGIC_COL_COUNT] = {
		{32,32,110,0},
		{33,33,110,0},
		{34,34,110,0},
		{35,35,110,0},
		{36,36,110,0},
		{37,37,110,0},
		{38,38,110,0},
		{39,39,110,0},
		{BLACK, BLACK, 200, 0},
		{WHITE, BLACK, 40, 0},
		{LTGREY, BLACK, 80, 0},
		{DKGREY, BLACK, 140, 0}
	};
	static TLucentType const WhiteCols[1] = {
		{1, WHITE, 80, 0}
	};
	static TLucentType const ShadowCols[SHADOW_COL_COUNT] = {
		{WHITE+1,	BLACK,130,0},
		{WHITE,		BLACK,170,0},
		{LTGREY,		BLACK,250,0},
		{DKGREY,		BLACK,250,0}
	};
	static TLucentType const UShadowCols[USHADOW_COL_COUNT] = {
		{LTGREEN,	BLACK,130,0}
	};
#endif

	// These colors are specifically chosen because they do not appear
	// on the original sprites of these animations. This means that without
	// the addon to make the animations use these specific color indices,
	// these tables do nothing.
	static TLucentType const SmokeCols[SMOKE_COL_COUNT] = {
		// For vehicle smoke (SMOKE_M)
		{PURPLE,  193,    210, 0},
		{CYAN,    194,    160, 0},
		{GREEN,   195,    110, 0},
		{LTGREEN, 196,     60, 0},
		// For missile smoke (SMOKEY)
		{YELLOW,  195,    210, 0},
		{PINK,    196,    160, 0},
		// For SAM Site translucency (SAMFIRE)
		{BROWN,   LTGREY, 160, 0},
		// Unused so far.
		{RED,     LTGREY,  60, 0}
	};

	/*
	---------------------- Invoke parent's init routine ----------------------
	*/
	MapClass::Init_Theater(theater);

	/*
	** Save the new theater value
	*/
	Theater = theater;

#ifndef DEMO
	/*
	** Unload old mixfiles, and cache the new ones
	*/
	sprintf(fullname, "%s.MIX", Theaters[Theater].Root);
	//if (Theater != LastTheater){
	if (TheaterData) {
		delete TheaterData;
	}
	TheaterData = new MixFileClass(fullname);
	TheaterData->Cache();
	//}

#endif
	/*
	** Register the hi-res icons mix file now since it is theater specific
	*/
	sprintf(iconname, "%.4sICNH.MIX", Theaters[Theater].Root);
	//if (Theater != LastTheater){
	if (TheaterIcons) {
		TheaterIcons->Free();
		delete TheaterIcons;
	}
	TheaterIcons = new MixFileClass(iconname);
	if (TheaterIcons) {
		TheaterIcons->Cache();
	}
	//}



	/*
	**	Load the custom palette associated with this theater.
	**	The fading palettes will have to be generated as well.
	*/
	sprintf(fullname, "%s.PAL", Theaters[theater].Root);
	void const * ptr = MixFileClass::Retrieve(fullname);
	Mem_Copy((void *)ptr, GamePalette, 768);


	Mem_Copy(GamePalette, OriginalPalette, 768);

	// Nyerguds's C&C Patch Project v1.04: Fixed corrupted bright colors in fading tables.
	// Fixed errors in table generating caused by blanking out of water colors.
	// Separate color source and fade target palettes solve this issue.
	/*
	**	Treat all animated water colors as the same color.
	*/
	Mem_Copy(OriginalPalette, colorpal, sizeof(colorpal));
	unsigned char cyclered = colorpal[CYCLE_COLOR_START*3 + 0];
	unsigned char cyclegrn = colorpal[CYCLE_COLOR_START*3 + 1];
	unsigned char cycleblu = colorpal[CYCLE_COLOR_START*3 + 2];
	int cycleend = CYCLE_COLOR_START + CYCLE_COLOR_COUNT;
	for (int col = CYCLE_COLOR_START; col < cycleend; ++col){
		colorpal[col*3 + 0] = cyclered;
		colorpal[col*3 + 1] = cyclegrn;
		colorpal[col*3 + 2] = cycleblu;
	}
	/*
	**	Make sure that remapping doesn't occur on the colors that cycle.
	*/
	memset(&GamePalette[CYCLE_COLOR_START*3], 0x3F, CYCLE_COLOR_COUNT*3);


#ifndef FADING_GENERATE
	CCFileClass(Fading_Table_Name("GREEN", theater)).Read(FadingGreen, sizeof(FadingGreen));
#else
	Build_Fading_Table(colorpal, GamePalette, FadingGreen, GREEN, 110);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("GREEN", theater)).Write(FadingGreen, sizeof(FadingGreen));
#endif
#endif
	if (theater == THEATER_DESERT) {
		FadingGreen[196] = 160;
	}

#ifndef FADING_GENERATE
	CCFileClass(Fading_Table_Name("YELLOW", theater)).Read(FadingYellow, sizeof(FadingYellow));
#else
	Build_Fading_Table(colorpal, GamePalette, FadingYellow, YELLOW, 140);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("YELLOW", theater)).Write(FadingYellow, sizeof(FadingYellow));
#endif
#endif

#ifndef FADING_GENERATE
	CCFileClass(Fading_Table_Name("RED", theater)).Read(FadingRed, sizeof(FadingRed));
#else
	Build_Fading_Table(colorpal, GamePalette, FadingRed, RED, 140);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("RED", theater)).Write(FadingRed, sizeof(FadingRed));
#endif
#endif

#ifndef FADING_GENERATE
	CCFileClass(Fading_Table_Name("MOUSE", theater)).Read(MouseTranslucentTable, sizeof(MouseTranslucentTable));
#else
	Build_Translucent_Table(colorpal, GamePalette, &MouseCols[0], 4, MouseTranslucentTable);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("MOUSE", theater)).Write(MouseTranslucentTable, sizeof(MouseTranslucentTable));
#endif
#endif

//	MouseDrawPtr = MouseTranslucentTable;
//	MouseDrawPtr2 = Add_Long_To_Pointer(MouseTranslucentTable, 256L);
//	MouseDrawVal = 1;
//	MouseDrawFlags = (int)SHAPE_GHOST;

#ifndef FADING_GENERATE
	CCFileClass(Fading_Table_Name("TRANS", theater)).Read(TranslucentTable, sizeof(TranslucentTable));
#else
	Build_Translucent_Table(colorpal, GamePalette, &MagicCols[0], MAGIC_COL_COUNT, TranslucentTable);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("TRANS", theater)).Write(TranslucentTable, sizeof(TranslucentTable));
#endif
#endif

// Nyerguds's C&C Patch Project v1.04: New translucency table for smoke.
/*
**	Extra filter specifically for smoke. This contains the light gray MOUSE one, but is set on
**	colors that typically don't exist in the vanilla smoke graphics. These are never
**	loaded from file, since the original game does not contain them.
*/
	Build_Translucent_Table(colorpal, GamePalette, &SmokeCols[0], SMOKE_COL_COUNT, SmokeTranslucentTable);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("SMOKE", theater)).Write(SmokeTranslucentTable, sizeof(SmokeTranslucentTable));
#endif

#ifndef FADING_GENERATE
	CCFileClass(Fading_Table_Name("WHITE", theater)).Read(WhiteTranslucentTable, sizeof(WhiteTranslucentTable));
#else
	Build_Translucent_Table(colorpal, GamePalette, &WhiteCols[0], 1, WhiteTranslucentTable);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("WHITE", theater)).Write(WhiteTranslucentTable, sizeof(WhiteTranslucentTable));
#endif
#endif

#ifndef FADING_GENERATE
	CCFileClass(Fading_Table_Name("SHADOW", theater)).Read(ShadowTrans, sizeof(ShadowTrans));
#else
	Build_Translucent_Table(colorpal, GamePalette, &ShadowCols[0], SHADOW_COL_COUNT, ShadowTrans);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("SHADOW", theater)).Write(ShadowTrans, sizeof(ShadowTrans));
#endif
#endif

#ifndef FADING_GENERATE
	CCFileClass(Fading_Table_Name("UNITS", theater)).Read(UnitShadow, sizeof(UnitShadow));
#else
	Conquer_Build_Translucent_Table(colorpal, GamePalette, &UShadowCols[0], USHADOW_COL_COUNT, UnitShadow);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("UNITS", theater)).Write(UnitShadow, sizeof(UnitShadow));
#endif
#endif

#ifndef FADING_GENERATE
	CCFileClass(Fading_Table_Name("SHADE", theater)).Read(FadingShade, sizeof(FadingShade));
#else
	Conquer_Build_Fading_Table(colorpal, GamePalette, FadingShade, BLACK, 150);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("SHADE", theater)).Write(FadingShade, sizeof(FadingShade));
#endif
#endif

#ifndef FADING_GENERATE
	CCFileClass(Fading_Table_Name("LIGHT", theater)).Read(FadingLight, sizeof(FadingLight));
#else
	Conquer_Build_Fading_Table(colorpal, GamePalette, FadingLight, WHITE, 85);
#ifdef FADING_WRITE
	CCFileClass(Fading_Table_Name("LIGHT", theater)).Write(FadingLight, sizeof(FadingLight));
#endif
#endif

	/*
	**	Create the shadow color used by aircraft. All color indices get affected
	**	by this filter, to create a ghost copy of the entire object.
	*/
	Conquer_Build_Fading_Table(colorpal, GamePalette, &SpecialGhost[256], BLACK, 100);
	for (int index = 0; index < 256; index++) {
		SpecialGhost[index] = 0;
	}
	// If the source graphics contain shadow color (even though they shouldn't), it's probably to use it
	// as translucent effect, so make it transparent on the shadow.
	SpecialGhost[256+LTGREEN] = 0;

	Build_Fading_Table(colorpal, GamePalette, FadingBrighten, WHITE, 25);


	/*
	**	Restore the palette since it was mangled while building the fading tables.
	*/
#ifdef NYERPATCH_OBSOLETE
	// Re-reading the file while the original is still in OriginalPalette? Doesn't seem very useful. -Nyer
	sprintf(fullname, "%s.PAL", Theaters[theater].Root);
	ptr = MixFileClass::Retrieve(fullname);
	Mem_Copy((void *)ptr, GamePalette, 768);
	Mem_Copy(GamePalette, OriginalPalette, 768);
#endif
	// Not really necessary since Fixup_Palette will also rebuild it based on OriginalPalette.
	Mem_Copy(OriginalPalette, GamePalette, 768);

	/*
	**	Adjust the palette according to the visual control option settings.
	*/
	Options.Fixup_Palette();
}


/***********************************************************************************************
 * DisplayClass::Text_Overlap_List -- Creates cell overlap list for specified text string.     *
 *                                                                                             *
 *    This routine is used to create an overlap list that specifies all the cells that are     *
 *    covered by the specified text string. This overlap list is used to handle map  refresh   *
 *    logic.                                                                                   *
 *                                                                                             *
 * INPUT:   text  -- Pointer to the text that would appear on the map and must have an         *
 *                   overlap list generated.                                                   *
 *                                                                                             *
 *          x,y   -- The coordinates that the text would appear (upper left corner).           *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to an overlap list that covers all cells "under" the text   *
 *          if were displayed at the coordinates specified. The list is actually a series of   *
 *          offsets from the display's upper left corner cell number.                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/06/1994 JLB : Created.                                                                 *
 *   12/07/1994 JLB : Sidebar fixup.                                                           *
 *   08/13/1995 JLB : Optimized for variable sized help text.                                  *
 *=============================================================================================*/
short const * DisplayClass::Text_Overlap_List(char const * text, int x, int y, int lines)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("short const * DisplayClass::Text_Overlap_List(char const * text, int x, int y, int lines)");
#endif
	static short _list[30];

	if (text) {
		short * ptr = &_list[0];
		int len = String_Pixel_Width(text)+CELL_PIXEL_W;
		int right = TacPixelX + Lepton_To_Pixel(TacLeptonWidth);

		/*
		**	If the help text would spill into the sidebar, then flag this fact, but
		**	shorten the apparent length so that the icon list calculation will
		**	function correctly.
		*/
		if (x+len >= TacPixelX+Lepton_To_Pixel(TacLeptonWidth)) {
			len = right-x;
			*ptr++ = REFRESH_SIDEBAR;
		}

		/*
		**	Build the list of overlap cell offset values according to the text
		**	coordinate and the length.
		*/
		int height = (((FontHeight * lines) + 23) / 24) * 24;

		if (x <= right) {
			CELL ul = Click_Cell_Calc(x, y-1);
			CELL lr = Click_Cell_Calc(x+len-1, Bound(y+height, TacPixelY, SeenBuff.Get_Height() - 1));

			if (ul == -1) ul = Click_Cell_Calc(x, y);
//			if (lr == -1) lr = Click_Cell_Calc(x+len, y);

			if (ul != -1 && lr != -1) {
				for (int yy = Cell_Y(ul); yy <= Cell_Y(lr); yy++) {
					for (int xx = Cell_X(ul); xx <= Cell_X(lr); xx++) {
						*ptr++ = XY_Cell(xx, yy) - Coord_Cell(TacticalCoord);
					}
				}
			}
		}

		*ptr = REFRESH_EOL;
	}
	return(_list);
}


/***********************************************************************************************
 * DisplayClass::Set_View_Dimensions -- Sets the tactical display screen coordinates.          *
 *                                                                                             *
 *    Use this routine to set the tactical map screen coordinates and dimensions. This routine *
 *    is typically used when the screen size or position changes as a result of the sidebar    *
 *    changing position or appearance.                                                         *
 *                                                                                             *
 * INPUT:   x,y   -- The X and Y pixel position on the screen for the tactical map upper left  *
 *                   corner.                                                                   *
 *                                                                                             *
 *          width -- The width of the tactical display (in pixels). If this parameter is       *
 *                   omitted, then the width will be as wide as the screen will allow.         *
 *                                                                                             *
 *          height-- The height of the tactial display (in pixels). If this parameter is       *
 *                   omitted, then the width wil be as wide as the screen will allow.          *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/06/1994 JLB : Created.                                                                 *
 *   06/27/1995 JLB : Adjusts tactical map position if necessary.                              *
 *=============================================================================================*/
void DisplayClass::Set_View_Dimensions(int x, int y, int width, int height)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Set_View_Dimensions(int x, int y, int width, int height)");
#endif
	if (width == -1) {
		width = SeenBuff.Get_Width() - x;
	}
	TacLeptonWidth = Pixel_To_Lepton(width);

	if (height == -1) {
		height = SeenBuff.Get_Height() - y;
	}
	TacLeptonHeight = Pixel_To_Lepton(height);

	/*
	**	Adjust the tactical cell if it is now in an invalid position
	**	because of the changed dimensions.
	*/
	int xx = Coord_X(TacticalCoord) - (MapCellX * CELL_LEPTON_W);
	int yy = Coord_Y(TacticalCoord) - (MapCellY * CELL_LEPTON_H);

	Confine_Rect(&xx, &yy, TacLeptonWidth, TacLeptonHeight, MapCellWidth * CELL_LEPTON_W, MapCellHeight * CELL_LEPTON_H);

	Set_Tactical_Position(XY_Coord(xx + (MapCellX * CELL_LEPTON_W), yy + (MapCellY * CELL_LEPTON_H)));

	TacPixelX = x;
	TacPixelY = y;
	WindowList[WINDOW_TACTICAL][WINDOWX] = x >> 3;
	WindowList[WINDOW_TACTICAL][WINDOWY] = y;
	WindowList[WINDOW_TACTICAL][WINDOWWIDTH] = width >> 3;
	WindowList[WINDOW_TACTICAL][WINDOWHEIGHT] = height;
	if (Window == WINDOW_TACTICAL) {
		Change_Window(0);
		Change_Window(Window);
	}
	IsToRedraw = true;
	Flag_To_Redraw(false);

	TacButton.X			= TacPixelX;
	TacButton.Y			= TacPixelY;
	TacButton.Width	= Lepton_To_Pixel(TacLeptonWidth);
	TacButton.Height	= Lepton_To_Pixel(TacLeptonHeight);
}


/***********************************************************************************************
 * DisplayClass::Set_Cursor_Shape -- Changes the shape of the terrain square cursor.           *
 *                                                                                             *
 *    This routine is used to set up the terrain cursor according to the size of the object    *
 *    that is to be placed down. The terrain cursor looks like an arbitrary collection of      *
 *    hatched square overlays. Typical use is when placing buildings.                          *
 *                                                                                             *
 * INPUT:   list  -- A pointer to the list that contains offsets to the cells that are to      *
 *                   be marked.                                                                *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1994 JLB : Created.                                                                 *
 *   06/26/1995 JLB : Puts placement cursor into static buffer.                                *
 *=============================================================================================*/
void DisplayClass::Set_Cursor_Shape(short const * list)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Set_Cursor_Shape(short const * list)");
#endif
	if (CursorSize) {
		Cursor_Mark(ZoneCell+ZoneOffset, false);
	}

	ZoneOffset = 0;

	if (list) {
		int	w,h;
		static short _list[50];

		memcpy(_list, list, sizeof(_list));
		CursorSize = _list;
		Get_Occupy_Dimensions (w, h, CursorSize);
		ZoneOffset = -(((h/2)*MAP_CELL_W)+(w/2));
		// ZoneOffsetLepton = ((unsigned short)(-(h/2) * 0x100) << 16 | (unsigned short)(-(w/2) * 0x100));
		Cursor_Mark(ZoneCell+ZoneOffset, true);
	} else {
		CursorSize = 0;
	}
}

void DisplayClass::Recheck_Placement(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Recheck_Placement(void)");
#endif
	if (PendingObject) {
		ProximityCheck = Passes_Proximity_Check(PendingObject);
		ProximityStealth = Stealth_Proximity_Check(PendingObject);
		Cursor_Mark(ZoneCell + ZoneOffset, true);
	}
}


/***********************************************************************************************
 * DisplayClass::Passes_Proximity_Check -- Determines if building placement is near friendly sq*
 *                                                                                             *
 *    This routine is used by the building placement cursor logic to determine whether the     *
 *    at the current cursor position if the building would be adjacent to another friendly     *
 *    building. In cases where this is not true, then the building cannot be placed at all.    *
 *    This determination is returned by the function.                                          *
 *                                                                                             *
 * INPUT:   object   -- The building object that the current placement system is examining.    *
 *                                                                                             *
 * OUTPUT:  bool; Can the pending building object be placed at the present cursor location     *
 *                checking only for proximity to friendly buildings?  If this isn't for a      *
 *                building type object, then this routine always returns true.                 *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/06/1994 JLB : Created.                                                                 *
 *   06/07/1994 JLB : Handles concrete check.                                                  *
 *=============================================================================================*/
bool DisplayClass::Passes_Proximity_Check(ObjectTypeClass const *object)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool DisplayClass::Passes_Proximity_Check(ObjectTypeClass const *object)");
#endif
	short const *ptr;

	/*
	** In editor mode, the proximity check always passes.
	*/
	if (Debug_Map) {
		return(true);
	}

	if (!object || !CursorSize || object->What_Am_I() != RTTI_BUILDINGTYPE) {
		return(true);
	}

	// Nyerguds's C&C Patch Project v1.04: Allow wall repair-replacement.
	FacingType startf = FACING_N;
	if (((BuildingTypeClass * )object)->IsWall)
	{
		startf = FACING_NONE;
	}

	/*
	**	Scan through all cells that the building foundation would cover. If any adjacent
	**	cells to these are of friendly persuasion, then consider the proximity check to
	**	have been a success.
	*/
	ptr = CursorSize;
	while (*ptr != REFRESH_EOL) {
		CELL	cell = ZoneCell + ZoneOffset + *ptr++;

		if (!In_Radar(cell)) return(false);
		CellClass * mapcell = &Map[cell];

		for (FacingType facing = startf; facing < FACING_COUNT; facing++) {
			// Nyerguds's C&C Patch Project v1.04: Upgrade boundary checks on proximity checks.
			if (!mapcell->Adjacent_Is_Valid(facing)) {
				continue;
			}
			CELL	newcell = Adjacent_Cell(cell, facing);
			if (!Map.In_Radar(newcell)) {
				continue;
			}

			/*
			**	The special cell ownership flag allows building adjacent
			**	to friendly walls and bibs even though there is no official
			**	building located there.
			*/
			if ((*this)[newcell].Owner == PendingHouse) {
				return(true);
			}

			// Nyerguds's C&C Patch Project v1.04: Fix helipad adjacency blocked by heli.
			/*
			**	Only check for buildings. Don't mind if they are covered with
			**	a unit (e.g. on helipads)
			*/
			BuildingClass * base = (*this)[newcell].Cell_Building();
			if (base && base->House->Class->House == PendingHouse) {
				return(true);
			}
		}
	}
	return(false);
}


/***********************************************************************************************
 * DisplayClass::Stealth_Proximity_Check -- Check if placement area contains cloaked objects.  *
 *                                                                                             *
 *    This routine is used by the building placement cursor logic to determine whether any     *
 *    objects in the placement grid are cloaked. If they are, then the precise position of     *
 *    the cloaked object is not revealed, but instead the entire grid will turn yellow.        *
 *                                                                                             *
 * INPUT:   object   -- The building object that the current placement system is examining.    *
 *                                                                                             *
 * OUTPUT:  bool; are there any blocking cloaked units?                                        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/12/2026 MM  : Created.                                                                 *
 *=============================================================================================*/
bool DisplayClass::Stealth_Proximity_Check(ObjectTypeClass const *object) {
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool DisplayClass::Stealth_Proximity_Check(ObjectTypeClass const *object)");
#endif

	short const *ptr;

	/*
	** In editor mode, show stealth units as normal.
	*/
	if (Debug_Map) {
		return(false);
	}

	if (!object || !CursorSize || object->What_Am_I() != RTTI_BUILDINGTYPE) {
		return(false);
	}

	// Nyerguds's C&C Patch Project v1.04: Allow wall repair-replacement.
	CELL	homecell = ZoneCell + ZoneOffset;
	BuildingTypeClass * btc = (BuildingTypeClass * )object;
	if (btc->IsWall && Map.In_Radar(homecell))
	{
		OverlayType ovl = OverlayTypeClass::From_Name(btc->IniName);
		CellClass * hcell = &Map[homecell];
		if (ovl != OVERLAY_NONE && hcell->Overlay == ovl && hcell->Owner == PendingHouse && !hcell->Cell_Techno()) {
			return(false);
		}
	}

	/*
	**	Scan through all cells that the building foundation would cover.
	*/
	ptr = CursorSize;
	bool anyStealth = false;
	while (*ptr != REFRESH_EOL) {
		CELL	cell = ZoneCell + ZoneOffset + *ptr++;
		CellClass * cellptr = &Map[cell];
		// Do not evaluate cells that aren't buildable anyway.
		if (!In_Radar(cell) || !Ground[cellptr->Land_Type()].Build ||
			(cellptr->Smudge != SMUDGE_NONE && SmudgeTypeClass::As_Reference(cellptr->Smudge).IsBib && cellptr->Owner != HOUSE_NONE)) {
			continue;
		}
		ObjectClass * occ = (*this)[cell].Cell_Techno();
		bool celluncloaked = false;
		bool cellcloaked = false;
		while (occ && occ->Is_Techno()) {
			TechnoClass * techno = (TechnoClass *) occ;
		 	if (techno->House->Class->House != PendingHouse) {
				if (techno->Cloak != CLOAKED) {
					celluncloaked = true;
					break;
				}
				cellcloaked = true;
			}
			// Only mark as stealth if no uncloaked objects were on this cell.
			if (!anyStealth) {
				anyStealth = !celluncloaked && cellcloaked;
			}
			occ = techno->Next;
		}
	}
	return(anyStealth);
}


/***********************************************************************************************
 * DisplayClass::Set_Cursor_Pos -- Controls the display and animation of the tac cursor.       *
 *                                                                                             *
 *    This routine controls the location, display, and animation of the                        *
 *    tactical map cursor.                                                                     *
 *                                                                                             *
 * INPUT:   pos   -- Position to move the cursor do. If -1 is passed then                      *
 *                   the cursor will just be hidden. If the position                           *
 *                   passed is the same as the last position passed in,                        *
 *                   then animation could occur (based on timers).                             *
 *                                                                                             *
 * OUTPUT:     none                                                                            *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/22/1991 JLB : Created.                                                                 *
 *   06/02/1994 JLB : Converted to member function.                                            *
 *   06/08/1994 JLB : If position is -1, then follow mouse.                                    *
 *   02/28/1995 JLB : Forces placement cursor to fit on map.                                   *
 *=============================================================================================*/
CELL DisplayClass::Set_Cursor_Pos(CELL pos)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("CELL DisplayClass::Set_Cursor_Pos(CELL pos)");
#endif
	CELL	prevpos;			// Last position of cursor (for jump-back reasons).

	/*
	**	Follow the mouse position if no cell number is provided.
	*/
	if (pos == -1) {
		pos = Click_Cell_Calc(Get_Mouse_X(), Get_Mouse_Y());
	}

	if (!CursorSize) {
		prevpos = ZoneCell;
		ZoneCell = pos;
		return(prevpos);
	}

	// The whole ZoneCell+ZoneOffset system was meant to center the mouse on the
	// placement grid, but it doesn't really work, due to bugs that occur when the
	// final cell produced by adding them together has a negative X or Y. Because
	// of this, Get_Occupy_Dimensions has always been disabled and just returns 0.
	// -Nyerguds

	/*
	**	Adjusts the position so that the placement cursor is never partway off the
	**	tactical map.
	*/
	int w,h;
	Get_Occupy_Dimensions(w, h, CursorSize);

	// Nyerguds's C&C Patch Project v1.04: Fix placement malfunctioning on lowest cell in nonstandard resolutions.
	// This code not only has errors with rounding down everything to cells BEFORE
	// adding coords and dimensions together, but it also restricts the placement
	// grid to the visible screen, which is extremely annoying for placing large
	// buildings. This would have been even worse in DOS resolution.
#ifdef NYERPATCH_OBSOLETE
	int x = Cell_X(pos + ZoneOffset);
	int y = Cell_Y(pos + ZoneOffset);

	if (x < Coord_XCell(TacticalCoord)) x = Coord_XCell(TacticalCoord);
//	if (x < TacMapX) x = TacMapX;
	if (y < Coord_YCell(TacticalCoord)) y = Coord_YCell(TacticalCoord);
//	if (y < TacMapY) y = TacMapY;
	if (x+w >= Coord_XCell(TacticalCoord) + Lepton_To_Cell(TacLeptonWidth)) x = Coord_XCell(TacticalCoord)+Lepton_To_Cell(TacLeptonWidth)-w;
//	if (x+w >= TacMapX+TacWidth) x = TacMapX+TacWidth-w;
	if (y+h >= Coord_YCell(TacticalCoord) + Lepton_To_Cell(TacLeptonHeight)) y = Coord_YCell(TacticalCoord)+Lepton_To_Cell(TacLeptonHeight)-h;
//	if (y+h >= TacMapY+TacHeight) y = TacMapY+TacHeight-h;
	pos = XY_Cell(x, y) - ZoneOffset;
#endif

	/*
	**	This checks to see if NO animation or drawing is to occur and, if so,
	**	exits.
	*/
	if (pos == ZoneCell) return(pos);

	prevpos = ZoneCell;

	/*
	**	If the cursor is visible, then handle the graphic update.
	**	Otherwise, just update the global position of the cursor.
	*/
	if (CursorSize) {

		/*
		** Erase the old cursor (if it exists) AND the cursor is moving.
		*/
		if (pos != ZoneCell && ZoneCell != -1) {
			Cursor_Mark(ZoneCell+ZoneOffset, false);
		}

		/*
		** Render the cursor (could just be animation).
		*/
		if (pos != -1) {
			Cursor_Mark(pos+ZoneOffset, true);
		}
	}
	ZoneCell = pos;
	ProximityCheck = Passes_Proximity_Check(PendingObject);
	ProximityStealth = Stealth_Proximity_Check(PendingObject);
	return(prevpos);
}


/***********************************************************************************************
 * DisplayClass::Get_Occupy_Dimensions -- computes width & height of the given occupy list     *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      w      ptr to fill in with height                                                      *
 *      h      ptr to fill in with width                                                       *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      none.                                                                                  *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/31/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Get_Occupy_Dimensions(int & w, int & h, short const *list)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Get_Occupy_Dimensions(int & w, int & h, short const *list)");
#endif
	w = 0;
	h = 0;
	if (!list) {
		return;
	}

	int min_x = MAP_CELL_W;
	int max_x = -MAP_CELL_W;
	int min_y = MAP_CELL_H;
	int max_y = -MAP_CELL_H;
	int x,y;

	// This never worked (it checked for "if (!list)", but enabling it
	// causes a gigantic mess of bugs related to negative cell coordinates
	// getting retrieved incorrectly. So I'm leaving this disabled.
	// -Nyerguds
	if (list) {
		return;
	}

	if (list) {
		/*
		** Loop through all cell offsets, accumulating max & min x- & y-coords
		*/
		while (*list != REFRESH_EOL) {
			/*
			** Compute x & y coords of the current cell offset.  We can't use Cell_X()
			** & Cell_Y(), because they use shifts to compute the values, and if the
			** offset is negative we'll get a bogus coordinate!
			*/
			x = (*list) % MAP_CELL_W;
			y = (*list) / MAP_CELL_W;

			max_x = MAX(max_x, x);
			min_x = MIN(min_x, x);
			max_y = MAX(max_y, y);
			min_y = MIN(min_y, y);

			list++;
		}

		w = MAX(1, max_x - min_x + 1);
		h = MAX(1, max_y - min_y + 1);
	}
}


/***********************************************************************************************
 * DisplayClass::Cursor_Mark -- Set or resets the cursor display flag bits.                    *
 *                                                                                             *
 *    This routine will clear or set the cursor display bits on the map.                       *
 *    If the bit is set, then the cursor will be rendered on that map                          *
 *    icon.                                                                                    *
 *                                                                                             *
 * INPUT:   pos   -- Position of the upper left corner of the cursor.                          *
 *                                                                                             *
 *          on    -- Should the bit be turned on?                                              *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Be sure that every call to set the bits is matched by a                         *
 *             corresponding call to clear the bits.                                           *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/04/1991 JLB : Created.                                                                 *
 *   06/02/1994 JLB : Converted to member function.                                            *
 *=============================================================================================*/
void DisplayClass::Cursor_Mark(CELL pos, bool on)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Cursor_Mark(CELL pos, bool on)");
#endif
	CELL const *ptr;
	CellClass *cellptr;

	if (pos == -1 || CursorSize == NULL) return;

	/*
	**	For every cell in the CursorSize list, invoke its Redraw_Objects and
	**	toggle its IsCursorHere flag
	*/
	ptr = CursorSize;
	while (*ptr != REFRESH_EOL) {
		CELL cell = pos + *ptr++;
		if (In_Radar(cell)) {
			cellptr = &(*this)[cell];
			cellptr->Redraw_Objects();
			if (on) {
				cellptr->IsCursorHere = true;
			} else {
				cellptr->IsCursorHere = false;
			}
		}
	}

	/*
	**	For every cell in the PendingObjectPtr's Overlap_List, invoke its
	**	Redraw_Objects routine.
	*/
	if (PendingObjectPtr) {
		ptr = PendingObjectPtr->Overlap_List();
		while (*ptr != REFRESH_EOL) {
			CELL cell = pos + *ptr++;
			if (In_Radar(cell)) {
				cellptr = &(*this)[cell];
				cellptr->Redraw_Objects();
			}
		}
	}
}


/***********************************************************************************************
 * DisplayClass::AI -- Handles the maintenance tasks for the map display.                      *
 *                                                                                             *
 *    This routine is called once per game display frame (15 times per second). It handles     *
 *    the mouse shape tracking and map scrolling as necessary.                                 *
 *                                                                                             *
 * INPUT:   input -- The next key just fetched from the input queue.                           *
 *                                                                                             *
 *          x,y   -- Mouse coordinates.                                                        *
 *                                                                                             *
 * OUTPUT:  Modifies the input code if necessary. When the input code is consumed, it gets     *
 *          set to 0.                                                                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/01/1994 JLB : Created.                                                                 *
 *   06/02/1994 JLB : Filters mouse click input.                                               *
 *   06/07/1994 JLB : Fixed so template click will behave right.                               *
 *   10/14/1994 JLB : Changing cursor shape over target.                                       *
 *   12/31/1994 JLB : Takes mouse coordinates as parameters.                                   *
 *   06/27/1995 JLB : Breaks out of rubber band mode if mouse leaves map.                      *
 *=============================================================================================*/
void DisplayClass::AI(KeyNumType & input, int x, int y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::AI(KeyNumType & input, int x, int y)");
#endif
	if (
		// Nyerguds's C&C Patch Project v1.04: Abort panning when touching top or side bar.
		// This solution isn't really ideal, but it'll do to prevent obvious problems.
		(IsRubberBand || IsPanDrag || IsTentativePan) &&
		(Get_Mouse_X() < TacPixelX ||
		Get_Mouse_Y() < TacPixelY ||
		Get_Mouse_X() >= (TacPixelX + Lepton_To_Pixel(TacLeptonWidth)) ||
		Get_Mouse_Y() >= (TacPixelY + Lepton_To_Pixel(TacLeptonHeight)))) {
			if (IsRubberBand) {
				Mouse_Left_Release(-1, Get_Mouse_X(), Get_Mouse_Y(), NULL, ACTION_NONE);
			}
			/*
			**	IsTentativePan indicates this is right mouse pan that includes a tentative phase.
			**	If panning is active without it, it is middle mouse panning.
			*/
			if (IsTentativePan) {
				Mouse_Right_Release();
			} else if (IsPanDrag) {
				Mouse_Middle_Release();
			}
	}

	MapClass::AI(input, x, y);
}


/***********************************************************************************************
 * DisplayClass::Submit -- Adds a game object to the map rendering system.                     *
 *                                                                                             *
 *    This routine is used to add an arbitrary (but tangible) game object to the map. It will  *
 *    be rendered (made visible) once it is submitted to this function. This function builds   *
 *    the list of game objects that get rendered each frame as necessary. It is possible to    *
 *    submit the game object to different rendering layers. All objects in a layer get drawn   *
 *    at the same time. Using this layer method it becomes possible to have objects "below"    *
 *    other objects.                                                                           *
 *                                                                                             *
 * INPUT:   object   -- Pointer to the object to add.                                          *
 *                                                                                             *
 *          layer    -- The layer to add the object to.                                        *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *   05/31/1994 JLB : Improved layer system.                                                   *
 *   05/31/1994 JLB : Sorts object position if this is for the ground layer.                   *
 *=============================================================================================*/
void DisplayClass::Submit(ObjectClass const * object, LayerType layer)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Submit(ObjectClass const * object, LayerType layer)");
#endif
	if (object) {
		Layer[layer].Submit(object, (layer == LAYER_GROUND));
	}
}


/***********************************************************************************************
 * DisplayClass::Remove -- Removes a game object from the rendering system.                    *
 *                                                                                             *
 *    Every object that is to disappear from the map must be removed from the rendering        *
 *    system.                                                                                  *
 *                                                                                             *
 * INPUT:   object   -- The object to remove.                                                  *
 *                                                                                             *
 *          layer    -- The layer to remove it from.                                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *   05/31/1994 JLB : Improved layer system.                                                   *
 *=============================================================================================*/
void DisplayClass::Remove(ObjectClass const * object, LayerType layer)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Remove(ObjectClass const * object, LayerType layer)");
#endif
	if (object) {
		Layer[layer].Delete((ObjectClass *)object);
	}
}


/***********************************************************************************************
 * DisplayClass::Click_Cell_Calc -- Determines cell from screen X & Y.                         *
 *                                                                                             *
 *    This routine is used to determine the cell that is located at the                        *
 *    screen pixel coordinates given. Typical use is when the player                           *
 *    clicks with the mouse on the tactical map.                                               *
 *                                                                                             *
 * INPUT:   x,y   -- Screen pixel coordinates.                                                 *
 *                                                                                             *
 * OUTPUT:  Returns with cell that is under the coordinates specified.                         *
 *          If the coordinate specified is outside of the tactical                             *
 *          map, then -1 is returned.                                                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/27/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
CELL DisplayClass::Click_Cell_Calc(int x, int y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("CELL DisplayClass::Click_Cell_Calc(int x, int y)");
#endif
	x -= TacPixelX;
	x = Pixel_To_Lepton(x);
	y -= TacPixelY;
	y = Pixel_To_Lepton(y);

	if ((unsigned)x < TacLeptonWidth &&
		(unsigned)y < TacLeptonHeight) {

		COORDINATE tcoord = XY_Coord(Pixel_To_Lepton(Lepton_To_Pixel(Coord_X(TacticalCoord))), Pixel_To_Lepton(Lepton_To_Pixel(Coord_Y(TacticalCoord))));

		// Nyerguds's C&C Patch Project: boundary checking on mouse coordinates.
		if (tcoord & MAP_COORDS_TEST) {
			return(-1);
		}

		return(Coord_Cell(Coord_Add(tcoord, XY_Coord(x, y))));
	}
	return(-1);
}


/***********************************************************************************************
 * DisplayClass::Read_INI -- Reads map control data from INI file.                             *
 *                                                                                             *
 *    This routine is used to read the map control data from the INI                           *
 *    file.                                                                                    *
 *                                                                                             *
 * INPUT:   buffer   -- Pointer to the loaded INI file data.                                   *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   The TriggerClass INI data must have been read before calling this function.     *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/27/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Read_INI(char *buffer)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Read_INI(char *buffer)");
#endif
	char	name[16];
	int len;						// Length of data in buffer.
	char *tbuffer;				// Accumulation buffer of Trigger names.
	char *trigsection = "CellTriggers";
	char buf[20];				// trigger name for a cell
	int cell;
	int i;

	/*
	**	Read the map dimensions.
	*/
	Set_Map_Dimensions(WWGetPrivateProfileInt("MAP", "X", 1, buffer),
		WWGetPrivateProfileInt("MAP", "Y", 1, buffer),
		WWGetPrivateProfileInt("MAP", "Width", MAP_CELL_W-2, buffer),
		WWGetPrivateProfileInt("MAP", "Height", MAP_CELL_H-2, buffer));

	/*
	**	The theater is determined at this point. There is specific data that
	**	is custom to this data. Load the custom data (as it related to terrain)
	**	at this point.
	*/
	WWGetPrivateProfileString("MAP", "Theater", Theaters[THEATER_DESERT].Name, name, 13, buffer);
	Theater = Theater_From_Name(name);

	/*
	** Remove any old theater specific uncompressed shapes
	*/
	//if (Theater != LastTheater){
	Reset_Theater_Shapes();
	//}

	/*
	**	Now that the theater is known, init the entire map hierarchy
	*/
	Init(Theater);

	/*
	**	Special initializations occur when the theater is known.
	*/
	TerrainTypeClass::Init(Theater);
	TemplateTypeClass::Init(Theater);
	OverlayTypeClass::Init(Theater);
	UnitTypeClass::Init(Theater);
	InfantryTypeClass::Init(Theater);
	BuildingTypeClass::Init(Theater);
	BulletTypeClass::Init(Theater);
	AnimTypeClass::Init(Theater);
	AircraftTypeClass::Init(Theater);
	SmudgeTypeClass::Init(Theater);

	/*
	**	Extra initializations. These are done right after the
	**	other Init here, but on savegames they are done after
	**	the full load, so all additional values are included.
	*/
	TerrainTypeClass::After_Init();
	TemplateTypeClass::After_Init();
	OverlayTypeClass::After_Init();
	UnitTypeClass::After_Init();
	InfantryTypeClass::After_Init();
	BuildingTypeClass::After_Init();
	BulletTypeClass::After_Init();
	AnimTypeClass::After_Init();
	AircraftTypeClass::After_Init();
	SmudgeTypeClass::After_Init();

	LastTheater = Theater;

	/*
	**	Read the Waypoint entries.
	*/
	for (i = 0; i < WAYPT_COUNT; i++) {
		sprintf(buf,"%d",i);
		Waypoint[i] = WWGetPrivateProfileInt ("Waypoints",buf,-1,buffer);
		if (Waypoint[i] != -1) {
			(*this)[Waypoint[i]].IsWaypoint = 1;
		}
	}

	/*
	**	Set the starting position (do this after Init(), which clears the cells'
	**	IsWaypoint flags).
	*/
	if (Waypoint[WAYPT_HOME] == -1) {
		Waypoint[WAYPT_HOME] = XY_Cell(MapCellX, MapCellY);
	}
	Set_Tactical_Position(Cell_Coord(Waypoint[WAYPT_HOME])&0xFF00FF00L);
	Views[0] = Views[1] = Views[2] = Views[3] = Waypoint[WAYPT_HOME];

	/*
	**	Read the cell trigger names, and assign TriggerClass pointers
	*/
	len = strlen(buffer) + 2;		// len is the length of the INI data
	tbuffer = buffer + len;			// tbuffer is after the INI data

	/*
	**	Read all entry names into 'tbuffer'.
	*/
	WWGetPrivateProfileString(trigsection, NULL, NULL, tbuffer, ShapeBufferSize-len, buffer);

	/*
	**	Loop through all CellTrigger entries.
	*/
	while (*tbuffer != '\0') {

		/*
		**	Get a cell trigger assignment.
		*/
		WWGetPrivateProfileString(trigsection, tbuffer, NULL, buf, sizeof(buf) - 1, buffer);

		/*
		**	Get cell # from entry name.
		*/
		cell = atoi(tbuffer);
		if (cell > 0 && cell < MAP_CELL_TOTAL && !(*this)[cell].IsTrigger) {

			/*
			**	Assign trigger pointer using trigger name.
			*/
			CellTriggers[cell] = TriggerClass::As_Pointer(buf);
			if (CellTriggers[cell]) {
				(*this)[cell].IsTrigger = 1;
				if (CellTriggers[cell]) {
					CellTriggers[cell]->AttachCount++;
				}
			}
		}

		/*
		**	Step to next entry name.
		*/
		tbuffer += strlen(tbuffer) + 1;
	}
}


/***********************************************************************************************
 * DisplayClass::Write_INI -- Writes map data into INI file.                                   *
 *                                                                                             *
 *    This routine is used to write the map control data into the INI                          *
 *    file. The scenario editor uses this when creating the scenario                           *
 *    startup file.                                                                            *
 *                                                                                             *
 * INPUT:   buffer   -- Pointer to INI file data.                                              *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/27/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
#ifdef SCENARIO_EDITOR
void DisplayClass::Write_INI(char *buffer)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Write_INI(char *buffer)");
#endif
	char entry[20];

	/*
	**	Save the map parameters.
	*/
	WWWritePrivateProfileString("MAP", "Theater", Theaters[Theater].Name, buffer);
	WWWritePrivateProfileInt("MAP", "X", MapCellX, buffer);
	WWWritePrivateProfileInt("MAP", "Y", MapCellY, buffer);
	WWWritePrivateProfileInt("MAP", "Width", MapCellWidth, buffer);
	WWWritePrivateProfileInt("MAP", "Height", MapCellHeight, buffer);

	/*
	**	Save the Waypoint entries.
	*/
	for (int i = 0; i < WAYPT_COUNT; i++) {
		sprintf(entry,"%d",i);
		WWWritePrivateProfileInt ("Waypoints",entry,Waypoint[i],buffer);
	}

	/*
	**	Erase the CellTriggers section.
	*/
	WWWritePrivateProfileString("CellTriggers",NULL,NULL,buffer);

	/*
	**	Save the cell's triggers.
	*/
	for (CELL cell = 0; cell < MAP_CELL_TOTAL; cell++) {
		if ((*this)[cell].IsTrigger) {

			/*
			**	Get cell trigger pointer.
			*/
			TriggerClass const * trig = CellTriggers[cell];

			/*
			**	Generate entry name.
			*/
			sprintf(entry,"%d",cell);

			/*
			**	Save entry.
			*/
			WWWritePrivateProfileString("CellTriggers", entry, trig->Get_Name(), buffer);
		}
	}
}
#endif // SCENARIO_EDITOR


/***********************************************************************************************
 * DisplayClass::Scroll_Map -- Scroll the tactical map in desired direction.                   *
 *                                                                                             *
 *    This routine is used to scroll the tactical map view in the desired                      *
 *    direction. It can also be used to determine if scrolling would be                        *
 *    legal without actually performing any scrolling action.                                  *
 *                                                                                             *
 * INPUT:   facing   -- The direction to scroll the tactical map.                              *
 *                                                                                             *
 *          distance -- The distance in leptons to scroll the map.                             *
 *                                                                                             *
 *          really   -- Should the map actually be scrolled?  If false,                        *
 *                      then only the legality of a scroll is checked.                         *
 *                                                                                             *
 * OUTPUT:  bool; Would scrolling in the desired direction be possible?                        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/07/1992 JLB : Created.                                                                 *
 *   05/20/1994 JLB : Converted to member function.                                            *
 *   08/09/1995 JLB : Added distance parameter.                                                *
 *   08/10/1995 JLB : Any direction scrolling.                                                 *
 *=============================================================================================*/
bool DisplayClass::Scroll_Map(DirType facing, int & distance, bool really)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool DisplayClass::Scroll_Map(DirType facing, int & distance, bool really)");
#endif
	/*
	**	If the distance is invalid then no further checking is required. Bail
	**	with a no-can-do flag.
	*/
	if (distance == 0) return(false);
	FacingType crude = Dir_Facing(facing);

	if (Coord_X(TacticalCoord) == Cell_To_Lepton(MapCellX) && crude != FACING_W) {
		if (crude == FACING_SW) facing = DIR_S;
		if (crude == FACING_NW) facing = DIR_N;
	}
	if (Coord_Y(TacticalCoord) == Cell_To_Lepton(MapCellY) && crude != FACING_N) {
		if (crude == FACING_NW) facing = DIR_W;
		if (crude == FACING_NE) facing = DIR_E;
	}
	if (Coord_X(TacticalCoord) + TacLeptonWidth == Cell_To_Lepton(MapCellX+MapCellWidth) && crude != FACING_E) {
		if (crude == FACING_NE) facing = DIR_N;
		if (crude == FACING_SE) facing = DIR_S;
	}
	if (Coord_Y(TacticalCoord) + TacLeptonHeight == Cell_To_Lepton(MapCellY+MapCellHeight) && crude != FACING_S) {
		if (crude == FACING_SE) facing = DIR_E;
		if (crude == FACING_SW) facing = DIR_W;
	}

	/*
	**	Determine the coordinate that it wants to scroll to.
	*/
	COORDINATE coord = Coord_Move(TacticalCoord, facing, distance);

	/*
	**	Clip the new coordinate to the edges of the game world.
	*/
	int xx = Coord_X(coord) - Cell_To_Lepton(MapCellX);
	int yy = Coord_Y(coord) - Cell_To_Lepton(MapCellY);
	bool shifted = Confine_Rect(&xx, &yy, TacLeptonWidth, TacLeptonHeight, Cell_To_Lepton(MapCellWidth), Cell_To_Lepton(MapCellHeight));
	if (xx < 0) {
		xx = 0;
		shifted = true;
	}
	if (yy < 0) {
		yy = 0;
		shifted = true;
	}
	coord = XY_Coord(xx + Cell_To_Lepton(MapCellX), yy + Cell_To_Lepton(MapCellY));

	/*
	**	If the desired scroll was bound by the edge of the map, then adjust the distance to more accurately
	**	reflect the actual distance moved.
	*/
	if (shifted) {
		distance = Distance(TacticalCoord, coord);
	}

	/*
	**	If the new coordinate is the same as the old, then no scrolling would occur.
	*/
	if (!distance || coord == TacticalCoord) return(false);

	/*
	**	Since the new coordinate is different than the old one, possibly adjust the real
	**	tactical map accordingly.
	*/
	if (really) {
		Set_Tactical_Position(coord);
		IsToRedraw = true;
		// Nyerguds's C&C Patch Project v1.04: Fix large scroll amounts causing refresh errors.
		bool completeRedraw = xx >= 0x0200 || yy >= 0x0200;
		Flag_To_Redraw(completeRedraw);
	}
	return(true);
}


/***********************************************************************************************
 * DisplayClass::Refresh_Cells -- Redraws all cells in list.                                   *
 *                                                                                             *
 *    This routine is used to flag all cells in the specified list for                         *
 *    redrawing.                                                                               *
 *                                                                                             *
 * INPUT:   cell  -- The origin cell that the list is offset from.                             *
 *                                                                                             *
 *          list  -- Pointer to a list of offsets from the origin cell.                        *
 *                   Each cell so specified is flagged for redraw.                             *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This routine is rather slow (by definition).                                    *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/14/1994 JLB : Created.                                                                 *
 *   08/01/1994 JLB : Simplified.                                                              *
 *=============================================================================================*/
void DisplayClass::Refresh_Cells(CELL cell, short const *list)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Refresh_Cells(CELL cell, short const *list)");
#endif
	if (*list == REFRESH_SIDEBAR) {
		list++;
	}
	while (*list != REFRESH_EOL) {
		CELL newcell = cell + *list++;
		if (In_Radar(newcell)) {
			(*this)[newcell].Redraw_Objects();
		}
	}
}


/***********************************************************************************************
 * DisplayClass::Cell_Shadow   -- Determine what shadow icon to use for the cell.              *
 *                                                                                             *
 *    This routine will examine the specified cell and adjacent cells to                       *
 *    determine what shadow icon to use.                                                       *
 *                                                                                             *
 * INPUT:   cell     -- The cell to examine.                                                   *
 *                                                                                             *
 * OUTPUT:  Returns with the shadow icon to use. -2= all black.                                *
 *                                                -1= map cell.                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/01/1994 JLB : Created.                                                                 *
 *   04/04/1994 JLB : Revamped for new shadow icon method.                                     *
 *   04/30/1994 JLB : Converted to member function.                                            *
 *=============================================================================================*/
int DisplayClass::Cell_Shadow(CELL cell)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int DisplayClass::Cell_Shadow(CELL cell)");
#endif
	int	index;
	int	value = -1;
	CellClass	*cellptr;
	static char const CardShadow[16] = {-2,0,1,2,3,-1,4,-1,5,6,-1,-1,7,-1,-1,-1};
	static char const DiagShadow[16] = {-2,8,9,-1,10,-1,-1,-1,11,-1,-1,-1,-1,-1,-1,-1};

	/*
	**	Don't map cells that are at the top or bottom edge. This solves
	**	problem of accessing cells off the top or bottom of the map and into
	**	who-knows-what memory.
	*/
	if ((unsigned)(Cell_Y(cell)-1) > MAP_CELL_H-2) return(-2);

	cellptr = &(*this)[cell];
	if (!cellptr->IsMapped) {

		/*
		**	Check the cardinal directions first. This will either result
		**	in a solution or the flag to check the diagonals.
		*/
		index = 0;
		cellptr--;
		if (cellptr->IsMapped) index |= 0x08;
		cellptr += MAP_CELL_W+1;
		if (cellptr->IsMapped) index |= 0x04;
		cellptr -= MAP_CELL_W-1;
		if (cellptr->IsMapped) index |= 0x02;
		cellptr -= MAP_CELL_W+1;
		if (cellptr->IsMapped) index |= 0x01;
		value = CardShadow[index];

		/*
		**	The diagonals must be checked, since the cardinal directions
		**	did not yield a valid result.
		*/
		if (value == -2) {
			index = 0;
			cellptr--;
			if (cellptr->IsMapped) index |= 0x08;
			cellptr += MAP_CELL_W*2;
			if (cellptr->IsMapped) index |= 0x04;
			cellptr += 2;
			if (cellptr->IsMapped) index |= 0x02;
			cellptr -= MAP_CELL_W*2;
			if (cellptr->IsMapped) index |= 0x01;
			value = DiagShadow[index];
		}

		/*
		**	Randomizer should go here. Add sets in multiples of 12.
		*/

	}
	return(value);
}


/***********************************************************************************************
 * DisplayClass::Map_Cell -- Mark specified cell as having been mapped.                        *
 *                                                                                             *
 *    This routine maps the specified cell. The cell must not already                          *
 *    have been mapped and the mapping player must be the human.                               *
 *    This routine will update any adjacent cell map icon as appropriate.                      *
 *                                                                                             *
 * INPUT:   cell  -- The cell to be mapped.                                                    *
 *                                                                                             *
 *          house -- The player that is doing the mapping.                                     *
 *                                                                                             *
 * OUTPUT:  bool; Was action taken to map this cell?                                           *
 *                                                                                             *
 * WARNINGS:   none.                                                                           *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/05/1992 JLB : Created.                                                                 *
 *   04/30/1994 JLB : Converted to member function.                                            *
 *   05/24/1994 JLB : Takes pointer to HouseClass.                                             *
 *=============================================================================================*/
bool DisplayClass::Map_Cell(CELL cell, HouseClass * house)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool DisplayClass::Map_Cell(CELL cell, HouseClass * house)");
#endif
	if (house != PlayerPtr || cell >= (CELL)Size) return(false);

	/*
	**	Don't bother remapping this cell if it is already mapped.
	*/
	if ((*this)[cell].IsMapped) {
		return(false);
	}

	/*
	** Mark the cell as being mapped.
	*/
	(*this)[cell].IsMapped = true;
	(*this)[cell].IsVisible = true;
	(*this)[cell].Redraw_Objects();
	Map.Radar_Pixel(cell);

	/*
	**	Check out all adjacent cells to see if they need
	**	to be mapped as well. This is necessary because of the
	**	"unique" method of showing shadowed cells. Many combinations
	**	are not allowed, and to fix this, just map the cells until
	**	all is ok.
	*/
	for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir++) {
		int	shadow;
		CELL c = Adjacent_Cell(cell, dir);

		// Nyerguds's TUC Quick Fix Patch v1.00: topofmap
		if ((unsigned)c >= MAP_CELL_TOTAL) continue;

		if (c != cell && !(*this)[c].IsMapped) {
			shadow = Cell_Shadow(c);

			/*
			**	Either map the cell or mark it to be refreshed. It
			**	will probably change form if it isn't actually mapped.
			*/
			if (shadow == -1) {
				Map_Cell(c, house);
			} else {
				if (shadow != -2) {
					(*this)[c].IsVisible = true;
					(*this)[c].Redraw_Objects();
					Map.Radar_Pixel(c);
				}
			}
		}
	}

	// Nyerguds's C&C Patch Project v1.04: Fix infantry reveal not processing whole cell.
	// Fix for infantry remaining unselectable and not getting targeted
	// after being revealed, because they are not all set to Revealed state.
	ObjectClass * tech = (*this)[cell].Cell_Occupier();
	while (tech) {
		if (tech->Is_Techno()) {
			tech->Revealed(house);
		}
		tech = tech->Next;
	}
	return(true);
}


/***********************************************************************************************
 * DisplayClass::Coord_To_Pixel -- Determines X and Y pixel coordinates.                       *
 *                                                                                             *
 *    This is the routine that figures out the location on the screen for                      *
 *    a specified coordinate. It is one of the fundamental routines                            *
 *    necessary for rendering the game objects. It performs some quick                         *
 *    tests to see if the coordinate is in a visible region and returns                        *
 *    this check as a boolean value.                                                           *
 *                                                                                             *
 * INPUT:   coord -- The coordinate to check.                                                  *
 *                                                                                             *
 *          x,y   -- Reference to the pixel coordinates that this                              *
 *                   coordinate would be when rendered.                                        *
 *                                                                                             *
 * OUTPUT:  bool; Is this coordinate in a visible portion of the map?                          *
 *                                                                                             *
 * WARNINGS:   If the coordinate is not in a visible portion of the                            *
 *             map, then this X and Y parameters are not set.                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/14/1994 JLB : Created.                                                                 *
 *   12/15/1994 JLB : Converted to member function.                                            *
 *   01/07/1995 JLB : Uses inline functions to extract coord components.                       *
 *   08/09/1995 JLB : Uses new coordinate system.                                              *
 *=============================================================================================*/
#define	EDGE_ZONE	(CELL_LEPTON_W*2)
bool DisplayClass::Coord_To_Pixel(COORDINATE coord, int &x, int &y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool DisplayClass::Coord_To_Pixel(COORDINATE coord, int &x, int &y)");
#endif
	if (coord) {
		int xtac = Pixel_To_Lepton(Lepton_To_Pixel(Coord_X(TacticalCoord)));
		int xoff = Pixel_To_Lepton(Lepton_To_Pixel(Coord_X(coord)));

		xoff = (xoff+EDGE_ZONE) - xtac;
		if ((unsigned)xoff <= TacLeptonWidth + EDGE_ZONE*2) {
			int ytac = Pixel_To_Lepton(Lepton_To_Pixel(Coord_Y(TacticalCoord)));
			int yoff = Pixel_To_Lepton(Lepton_To_Pixel(Coord_Y(coord)));

			yoff = (yoff+EDGE_ZONE) - ytac;
			if ((unsigned)yoff <= TacLeptonHeight + EDGE_ZONE*2) {
				x = Lepton_To_Pixel(xoff)-CELL_PIXEL_W*2;
				y = Lepton_To_Pixel(yoff)-CELL_PIXEL_H*2;
				return(true);
			}
		}
	}
	return(false);
}


/*
** Cohen-Sutherland clipping region codes.
*/
enum LineClippingType{
	CLIP_INSIDE = 0,
	CLIP_LEFT   = 1 << 0,
	CLIP_RIGHT  = 1 << 1,
	CLIP_TOP    = 1 << 2,
	CLIP_BOTTOM = 1 << 3
};

/*
** Detect clipping.
*/
static int Clip_OutCode(int x, int y, int left, int right, int top, int bottom)
{
	int code = 0;
	if (x < left)   code |= CLIP_LEFT;
	if (x > right)  code |= CLIP_RIGHT;
	if (y < top)    code |= CLIP_TOP;
	if (y > bottom) code |= CLIP_BOTTOM;
	return code;
}

/***********************************************************************************************
 * DisplayClass::Push_Onto_TacMap -- Moves x & y coords to being on tactical map               *
 *                                                                                             *
 * This routine expects a line to be drawn between SOURCE & DEST, so it pushes the coords to   *
 * be within the region bounded by TacMapX,Y - + TacMapW,H.                                    *
 *                                                                                             *
 * INPUT:   source, dest -- References to the coordinates to check.                            *
 *                                                                                             *
 * OUTPUT:  bool; Are these coordinates in a visible portion of the map?                       *
 *                Returns true if the pushed source & dest are visible, but if neither are     *
 *                within the map, then it returns false.                                       *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/27/1995 BWG : Created.                                                                 *
 *   12/19/2026 MM  : Replaced with Cohen-Sutherland clipping algorithm.                       *
 *=============================================================================================*/
bool DisplayClass::Push_Onto_TacMap(COORDINATE &source, COORDINATE &dest)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool DisplayClass::Push_Onto_TacMap(COORDINATE &source, COORDINATE &dest)");
#endif
	if (!source || !dest) return(false);

	int x1 = Coord_X(source);
	int y1 = Coord_Y(source);
	int x2 = Coord_X(dest);
	int y2 = Coord_Y(dest);
	int left = Coord_X(TacticalCoord);
	int right = left + TacLeptonWidth - 1;
	int top = Coord_Y(TacticalCoord);
	int bottom = top + TacLeptonHeight - 1;

#ifdef NYERPATCH_OBSOLETE
	if (x1 < left && x2 < left) return(false);
	if (x1 > right && x2 > right) return(false);
	if (y1 < top && y2 < top) return(false);
	if (y1 > bottom && y2 > bottom) return(false);

	x1 = Bound(x1, left, right);
	x2 = Bound(x2, left, right);
	y1 = Bound(y1, top, bottom);
	y2 = Bound(y2, top, bottom);

	source = XY_Coord(x1, y1);
	dest = XY_Coord(x2, y2);
	return(true);
#endif

	/*
	**	Clip the line against the tactical viewport.
	**	This uses the Cohen-Sutherland clipping algorithm.
	*/
	int code1 = Clip_OutCode(x1, y1, left, right, top, bottom);
	int code2 = Clip_OutCode(x2, y2, left, right, top, bottom);
	bool accept = false;
	for (;;) {
		if ((code1 | code2) == CLIP_INSIDE) {
			/*
			**	Both endpoints are inside; accept and exit loop.
			*/
			accept = true;
			break;
		} else if ((code1 & code2) != CLIP_INSIDE) {
			/*
			**	Both endpoints are outside on the same side.
			**	The line cannot intersect the viewport.
			*/
			return(false);
		}

		/*
		**	Select whichever endpoint is outside.
		*/
		int code = code1 ? code1 : code2;

		int x = 0;
		int y = 0;

		/*
		**	Calculate the actual intersection with the
		**	appropriate viewport boundary.
		*/
		if (code & CLIP_TOP) {
			y = top;
			x = x1 + (int)(((long)(x2 - x1) * (top - y1)) / (y2 - y1));
		}
		else if (code & CLIP_BOTTOM) {
			y = bottom;
			x = x1 + (int)(((long)(x2 - x1) * (bottom - y1)) / (y2 - y1));
		}
		else if (code & CLIP_RIGHT) {
			x = right;
			y = y1 + (int)(((long)(y2 - y1) * (right - x1)) / (x2 - x1));
		}
		else if (code & CLIP_LEFT) {
			x = left;
			y = y1 + (int)(((long)(y2 - y1) * (left - x1)) / (x2 - x1));
		}

		/*
		**	Replace the outside endpoint with the intersection.
		*/
		if (code == code1) {
			x1 = x;
			y1 = y;
			code1 = Clip_OutCode(x1, y1, left, right, top, bottom);
		} else {
			x2 = x;
			y2 = y;
			code2 = Clip_OutCode(x2, y2, left, right, top, bottom);
		}
	}

	/*
	** Both endpoints now describe the clipped line.
	*/
	if (accept) {
		source = XY_Coord(x1, y1);
		dest   = XY_Coord(x2, y2);
	}
	return(accept);
}


/***********************************************************************************************
 * DisplayClass::Cell_Object -- Determines what has been clicked on.                           *
 *                                                                                             *
 *    This routine is used to determine what the player has clicked on.                        *
 *    It is passed the cell that the click was on and it then examines                         *
 *    the cell and returns with a pointer to the object that is there.                         *
 *                                                                                             *
 * INPUT:   cell  -- The cell that has been clicked upon.                                      *
 *                                                                                             *
 *          x,y   -- Optional offsets from the upper left corner of the cell to be used in     *
 *                   determining exactly which object in the cell is desired.                  *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the object that is "clickable" in                        *
 *          the specified cell.                                                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/14/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
ObjectClass * DisplayClass::Cell_Object(CELL cell, int x, int y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ObjectClass * DisplayClass::Cell_Object(CELL cell, int x, int y)");
#endif
	return(*this)[cell].Cell_Object(x, y);
}


/***********************************************************************************************
 * DisplayClass::Draw_It -- Draws the tactical map.                                            *
 *                                                                                             *
 *    This will draw the tactical map at the recorded position.   This                         *
 *    routine is used whenever the tactical map moves or needs to be                           *
 *    completely redrawn. It will handle making the necessary adjustments                      *
 *    to accomodate a moving cursor.                                                           *
 *                                                                                             *
 * INPUT:      forced   -- bool; force redraw of the entire display?                           *
 *                                                                                             *
 * OUTPUT:     none                                                                            *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   04/15/1991 JLB : Created. (benchmark = 292)                                               *
 *   04/15/1991 JLB : Added _cell2meta[] reference array (206)                                 *
 *   04/15/1991 JLB : Added actual map reference for terrain (207)                             *
 *   04/16/1991 JLB : _cell2meta converted to int (194)                                        *
 *   04/16/1991 JLB : References actual CellIcon[] array (204)                                 *
 *   04/16/1991 JLB : Cell size increased to 16 x 16 (167)                                     *
 *   04/17/1991 JLB : Cell based tactical map rendering (165)                                  *
 *   04/22/1991 JLB : Uses Draw_Stamp() for icon rendering (426)                               *
 *   04/22/1991 JLB : Draw_Stamp uses LogicPage now (276)                                      *
 *   04/23/1991 JLB : Map active location cursor (334)                                         *
 *   05/02/1991 JLB : Added smoothing and 3 icons sets (431)                                   *
 *   05/22/1991 JLB : Broken into Draw_Map() and Refresh_Map().                                *
 *   09/14/1991 JLB : Uses Refresh_Cell when new cells scroll onto display.                    *
 *   05/12/1992 JLB : Destination page support.                                                *
 *   02/14/1994 JLB : Revamped.                                                                *
 *   05/01/1994 JLB : Converted to member function.                                            *
 *   12/15/1994 JLB : Updated to work with display heirarchy.                                  *
 *   12/24/1994 JLB : Examines redraw bit intelligently.                                       *
 *   12/24/1994 JLB : Combined with old Refresh_Map() function.                                *
 *   01/10/1995 JLB : Rubber band drawing.                                                     *
 *=============================================================================================*/
void DisplayClass::Draw_It(bool forced)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Draw_It(bool forced)");
#endif
	int	x,y;			// Working cell index values.

	MapClass::Draw_It(forced);

	if (IsToRedraw || forced) {
		IsToRedraw = false;

		/*
		**	In rubber band mode, mark all cells under the "rubber band" to be
		**	redrawn.
		*/
		Refresh_Band();
#ifdef MOUSE_PANNING
		Refresh_Pan(false);
#endif

		/*
		** If the multiplayer message system is displaying one or more messages,
		** flag all cells covered by the messages to redraw.  This will prevent
		** messages from smearing the map if it scrolls.
		*/
		int num = Messages.Num_Messages();
		if (num) {
			CELL cell;
			for (cell = Coord_Cell(TacticalCoord); cell < Coord_Cell(TacticalCoord) + Lepton_To_Cell(TacLeptonWidth)+1; cell++) {
				(*this)[cell].Redraw_Objects();
			}
			for (cell = Coord_Cell(TacticalCoord) + MAP_CELL_W;
				cell < Coord_Cell(TacticalCoord) + MAP_CELL_W + Lepton_To_Cell(TacLeptonWidth)+1; cell++) {
				(*this)[cell].Redraw_Objects();
			}
			if (num > 1) {
				for (cell = Coord_Cell(TacticalCoord) + MAP_CELL_W*2;
					cell < Coord_Cell(TacticalCoord) + MAP_CELL_W*2 + Lepton_To_Cell(TacLeptonWidth)+1; cell++) {
					(*this)[cell].Redraw_Objects();
				}
			}
			if (num > 3) {
				for (cell = Coord_Cell(TacticalCoord) + MAP_CELL_W*3;
					cell < Coord_Cell(TacticalCoord) + MAP_CELL_W*3 + Lepton_To_Cell(TacLeptonWidth)+1; cell++) {
					(*this)[cell].Redraw_Objects();
				}
			}
			if (num > 4) {
				for (cell = Coord_Cell(TacticalCoord) + MAP_CELL_W*4;
					cell < Coord_Cell(TacticalCoord) + MAP_CELL_W*4 + Lepton_To_Cell(TacLeptonWidth)+1; cell++) {
					(*this)[cell].Redraw_Objects();
				}
			}
		}

		/*
		**	Check for a movement of the tactical map. If there has been some
		**	movement, then part (or all) of the icons must be redrawn.
		*/
		if (Lepton_To_Pixel(Coord_X(DesiredTacticalCoord)) != Lepton_To_Pixel(Coord_X(TacticalCoord)) ||
			Lepton_To_Pixel(Coord_Y(DesiredTacticalCoord)) != Lepton_To_Pixel(Coord_Y(TacticalCoord))) {

			int xmod = Lepton_To_Pixel(Coord_X(DesiredTacticalCoord));
			int ymod = Lepton_To_Pixel(Coord_Y(DesiredTacticalCoord));

			int oldx = Lepton_To_Pixel(Coord_X(TacticalCoord))-xmod;		// Old relative offset.
			int oldy = Lepton_To_Pixel(Coord_Y(TacticalCoord))-ymod;

			int oldw = Lepton_To_Pixel(TacLeptonWidth)-ABS(oldx);			// Replicable width.
			int oldh = Lepton_To_Pixel(TacLeptonHeight)-ABS(oldy);		// Replicable height.

			if (oldw < 1) forced = true;
			if (oldh < 1) forced = true;

			/*
			** Work out which map edges need to be redrawn
			*/
			BOOL redraw_right = (oldx < 0) ? TRUE : FALSE;		//Right hand edge
			BOOL redraw_left  = (oldx > 0) ? TRUE : FALSE;		//Left hand edge
			BOOL redraw_bottom= (oldy < 0) ? TRUE : FALSE;		//Bottom edge
			BOOL redraw_top	= (oldy > 0) ? TRUE : FALSE;		//Top edge


//Colour_Debug(2);
			/*
			**	Blit any replicable block to avoid having to drawstamp.
			*/
			CachedIconsDrawn=0;
			UnCachedIconsDrawn=0;
			if (!forced && (oldw != Lepton_To_Pixel(TacLeptonWidth) || oldh != Lepton_To_Pixel(TacLeptonHeight))) {
				Set_Cursor_Pos(-1);
				/*
				** If hid page is in video memory then we may nned to blit from the seen page to
				**  avoid blitting an overlapped region.
				*/
				if (HidPage.Get_IsDirectDraw() && !OverlappedVideoBlits){
					Hide_Mouse();
							SeenBuff.Blit(HidPage,
									((oldx < 0) ? -oldx : 0) +TacPixelX,
									((oldy < 0) ? -oldy : 0) +TacPixelY,
									((oldx < 0) ? 0 : oldx) +TacPixelX,
									((oldy < 0) ? 0 : oldy) +TacPixelY,
									oldw,
									oldh);
					Show_Mouse();
				}else{
					HidPage.Blit(HidPage,
									((oldx < 0) ? -oldx : 0) +TacPixelX,
									((oldy < 0) ? -oldy : 0) +TacPixelY,
									((oldx < 0) ? 0 : oldx) +TacPixelX,
									((oldy < 0) ? 0 : oldy) +TacPixelY,
									oldw,
									oldh);
				}
			} else {
				forced = true;
			}

			if (oldx < 0) oldx = 0;
			if (oldy < 0) oldy = 0;

			/*
			** Record new map position for future reference.
			*/
			ScenarioInit++;
			Set_Tactical_Position(DesiredTacticalCoord);
			ScenarioInit--;

			if (!forced) {

				/*
				**
				**	Set the 'redraw stamp' bit for any cells that could not be copied.
				**
				*/
				int startx = -Lepton_To_Pixel(Coord_XLepton(TacticalCoord));
				int starty = -Lepton_To_Pixel(Coord_YLepton(TacticalCoord));
				oldw -= 24;
				oldh -= 24;

				if (abs(oldx) < 0x25 && abs(oldy) < 0x25){

					/*
					** The width of the area we redraw depends on the scroll speed
					*/
					int extra_x = (abs(oldx)>=16) ? 2 : 1;
					int extra_y = (abs(oldy)>=16) ? 2 : 1;

					/*
					** Flag the cells across the top of the visible area if required
					*/
					if (redraw_top){
						for (y = starty; y <= starty+CELL_PIXEL_H*extra_y; y += CELL_PIXEL_H) {
							for (x = startx; x <= Lepton_To_Pixel(TacLeptonWidth)+((CELL_PIXEL_W*2)); x += CELL_PIXEL_W) {
								CELL c = Click_Cell_Calc(Bound(x, 0, Lepton_To_Pixel(TacLeptonWidth)-1) + TacPixelX,
											Bound(y, 0, Lepton_To_Pixel(TacLeptonHeight)-1) + TacPixelY);

								if (c != -1) (*this)[c].Redraw_Objects(true);
							}
						}
					}

					/*
					** Flag the cells across the bottom of the visible area if required
					*/
					if (redraw_bottom){
						for (y = Lepton_To_Pixel(TacLeptonHeight)-CELL_PIXEL_H*(1+extra_y); y <= Lepton_To_Pixel(TacLeptonHeight)+CELL_PIXEL_H*3; y += CELL_PIXEL_H) {
							for (x = startx; x <= Lepton_To_Pixel(TacLeptonWidth)+((CELL_PIXEL_W*2)); x += CELL_PIXEL_W) {
								CELL c = Click_Cell_Calc(Bound(x, 0, Lepton_To_Pixel(TacLeptonWidth)-1) + TacPixelX,
											Bound(y, 0, Lepton_To_Pixel(TacLeptonHeight)-1) + TacPixelY);

								if (c != -1) (*this)[c].Redraw_Objects(true);
							}
						}
					}

					/*
					** Flag the cells down the left of the visible area if required
					*/
					if (redraw_left){
						for (x = startx; x <= startx + CELL_PIXEL_W*extra_x; x += CELL_PIXEL_W) {
							for (y = starty; y <= Lepton_To_Pixel(TacLeptonHeight)+((CELL_PIXEL_H*2)); y += CELL_PIXEL_H) {
								CELL c = Click_Cell_Calc(Bound(x, 0, Lepton_To_Pixel(TacLeptonWidth)-1) + TacPixelX,
											Bound(y, 0, Lepton_To_Pixel(TacLeptonHeight)-1) + TacPixelY);

								if (c != -1) (*this)[c].Redraw_Objects(true);
							}
						}
					}

					/*
					** Flag the cells down the right of the visible area if required
					*/
					if (redraw_right){
						for (x = Lepton_To_Pixel(TacLeptonWidth)-CELL_PIXEL_W*(extra_x+1); x <= Lepton_To_Pixel(TacLeptonWidth)+CELL_PIXEL_W*3; x += CELL_PIXEL_W) {
							for (y = starty; y <= Lepton_To_Pixel(TacLeptonHeight)+((CELL_PIXEL_H*2)); y += CELL_PIXEL_H) {
								CELL c = Click_Cell_Calc(Bound(x, 0, Lepton_To_Pixel(TacLeptonWidth)-1) + TacPixelX,
											Bound(y, 0, Lepton_To_Pixel(TacLeptonHeight)-1) + TacPixelY);

								if (c != -1) (*this)[c].Redraw_Objects(true);
							}
						}
					}

				}else{

					/*
					**	Set the 'redraw stamp' bit for any cells that could not be copied.
					*/
					int startx = -Lepton_To_Pixel(Coord_XLepton(TacticalCoord));
					int starty = -Lepton_To_Pixel(Coord_YLepton(TacticalCoord));
					oldw -= 24;
					oldh -= 24;
					for (y = starty; y <= Lepton_To_Pixel(TacLeptonHeight)+((CELL_PIXEL_H*2)); y += CELL_PIXEL_H) {
						for (x = startx; x <= Lepton_To_Pixel(TacLeptonWidth)+((CELL_PIXEL_W*2)); x += CELL_PIXEL_W) {
							if (x <= oldx || x >= oldx+oldw || y <= oldy || y >= oldy+oldh) {
								CELL c = Click_Cell_Calc(Bound(x, 0, Lepton_To_Pixel(TacLeptonWidth)-1) + TacPixelX,
											Bound(y, 0, Lepton_To_Pixel(TacLeptonHeight)-1) + TacPixelY);

								if (c != -1) {
									(*this)[c].Redraw_Objects(true);
								}
							}
						}
					}
				}
			}

		} else {

			/*
			**	Set the tactical coordinate just in case the desired tactical has changed but
			**	not enough to result in any visible map change. This is likely to occur with very
			**	slow scroll rates.
			*/
			ScenarioInit++;
			if (DesiredTacticalCoord != TacticalCoord) {
				Set_Tactical_Position(DesiredTacticalCoord);
			}
			ScenarioInit--;
		}

		/*
		**	If the entire tactical map is forced to be redrawn, then set all the redraw flags
		**	and let the normal processing take care of the rest.
		*/
		if (forced) {
			CellRedraw.Set();
		}

//Colour_Debug(3);
		/*
		**	The first order of business is to redraw all the underlying icons that are
		**	flagged to be redrawn.
		*/
		//Redraw_Icons(CELL_BLIT_ONLY);
		Redraw_Icons(0);

		/*
		**	Once the icons are drawn, duplicate the bottom line of the screen into the phantom
		**	area one line below the screen. This causes the predator effect to work on any
		**	shape drawn at the bottom of the screen.
		*/
//Colour_Debug(4);
#ifdef FIX_ME_LATER
//		HidPage.Blit(HidPage, 0, HidPage.Get_Height()-1, 0, HidPage.Get_Height(), HidPage.Get_Width(), 1, false);
#endif //FIX_ME_LATER
		if (HidPage.Lock()){

			//Redraw_Icons(CELL_DRAW_ONLY);

			/*
			**	Redraw the game objects layer by layer. The layer drawing occurs on the ground layer
			**	first and then followed by all the layers in increasing altituded.
			*/
			for (LayerType layer = LAYER_GROUND; layer < LAYER_COUNT; layer++) {
				for (int index = 0; index < Layer[layer].Count(); index++) {
					Layer[layer][index]->Render(forced);
				}
			}

			/*
			**	Finally, redraw the shadow overlay as necessary.
			*/
//Colour_Debug(5);
			Redraw_Shadow();
		}

		Redraw_Shadow_Rects();

		HidPage.Unlock();

//Colour_Debug(8);
		/*
		**	Draw the rubber band over the top of it all.
		*/
		if (IsRubberBand) {
			LogicPage->Draw_Rect(BandX+TacPixelX, BandY+TacPixelY, NewX+TacPixelX, NewY+TacPixelY, WHITE);
#ifdef MOUSE_PANNING
		} else if (IsPanDrag && Options.ShowPanScrollLine) {
			LogicPage->Draw_Line(PanX+TacPixelX, PanY+TacPixelY, NewPanX+TacPixelX, NewPanY+TacPixelY, LTGREEN);
#endif
		}
		/*
		**	Clear the redraw flags so that normal redraw flag setting can resume.
		*/
		CellRedraw.Reset();
//Colour_Debug(0);

#ifdef SCENARIO_EDITOR
		/*
		**	If we're placing an object (PendingObject is non-NULL), and that object
		**	is NOT an icon, smudge, or overlay, draw it here.
		**	Terrain, Buildings & Aircraft aren't drawn at the cell's center coord;
		**	they're drawn at the upper left coord, so I have to AND the coord value
		**	with 0xFF00FF00 to strip off the lepton coordinates, but leave the
		**	cell coordinates.
		*/
		if (Debug_Map && PendingObjectPtr) {
			PendingObjectPtr->Coord = PendingObjectPtr->Class_Of().Coord_Fixup(Cell_Coord(ZoneCell + ZoneOffset));
			PendingObjectPtr->Render(true);
		}
#endif
	}
}


/***********************************************************************************************
 * DisplayClass::Redraw_Icons -- Draws all terrain icons necessary.                            *
 *                                                                                             *
 *    This routine will redraw all of the terrain icons that are flagged                       *
 *    to be redrawn.                                                                           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none.                                                                           *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/14/1994 JLB : Created.                                                                 *
 *   05/01/1994 JLB : Converted to member function.                                            *
 *   06/20/1994 JLB : Uses cell drawing support function.                                      *
 *   12/06/1994 JLB : Scans tactical view in separate row/colum loops                          *
 *   12/24/1994 JLB : Uses the cell bit flag array to determine what to redraw.                *
 *=============================================================================================*/
void DisplayClass::Redraw_Icons(int draw_flags)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Redraw_Icons(int draw_flags)");
#endif
	IsShadowPresent = false;
	for (int y = -Coord_YLepton(TacticalCoord); y <= TacLeptonHeight; y += CELL_LEPTON_H) {
		for (int x = -Coord_XLepton(TacticalCoord); x <= TacLeptonWidth; x += CELL_LEPTON_W) {
			COORDINATE coord = Coord_Add(TacticalCoord, XY_Coord(x, y));
			CELL cell = Coord_Cell(coord);
			coord = Cell_Coord(cell) & 0xFF00FF00L;

			/*
			**	Only cells flagged to be redraw are examined.
			*/
			if (In_View(cell) && Is_Cell_Flagged(cell)) {
				int xpixel;
				int ypixel;

				if (Coord_To_Pixel(coord, xpixel, ypixel)) {
					CellClass * cellptr = &(*this)[Coord_Cell(coord)];

					/*
					**	If there is a portion of the underlying icon that could be visible,
					**	then draw it.  Also draw the cell if the shroud is off.
					*/
					if (cellptr->IsVisible || Debug_Unshroud) {
						cellptr->Draw_It(xpixel, ypixel, draw_flags);
					}

					/*
					**	If any cell is not fully mapped, then flag it so that the shadow drawing
					**	process will occur.  Only draw the shadow if Debug_Unshroud is false.
					*/
					if (!cellptr->IsMapped && !Debug_Unshroud) {
						IsShadowPresent = true;
					}
				}
			}
		}
	}
}


/***********************************************************************************************
 * DisplayClass::Redraw_Shadow -- Draw the shadow overlay.                                     *
 *                                                                                             *
 *    This routine is called after all other tactical map rendering takes place. It draws      *
 *    the shadow map over the tactical map.                                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/01/1995 JLB : Created.                                                                 *
 *   08/06/1995 JLB : Clips the fill rect if necessary.                                        *
 *=============================================================================================*/
void DisplayClass::Redraw_Shadow(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Redraw_Shadow(void)");
#endif
	if (IsShadowPresent) {
		for (int y = -Coord_YLepton(TacticalCoord); y <= TacLeptonHeight; y += CELL_LEPTON_H) {
			for (int x = -Coord_XLepton(TacticalCoord); x <= TacLeptonWidth; x += CELL_LEPTON_W) {
				COORDINATE coord = Coord_Add(TacticalCoord, XY_Coord(x, y));
				CELL cell = Coord_Cell(coord);
				coord = Cell_Coord(cell) & 0xFF00FF00;

				/*
				**	Only cells flagged to be redraw are examined.
				*/
				if (In_View(cell) && Is_Cell_Flagged(cell)) {
					int xpixel;
					int ypixel;

					if (Coord_To_Pixel(coord, xpixel, ypixel)) {
						CellClass * cellptr = &(*this)[Coord_Cell(coord)];

						if (!cellptr->IsMapped) {
							if (cellptr->IsVisible) {
								int shadow = Cell_Shadow(cell);
								if (shadow >= 0) {
									CC_Draw_Shape(ShadowShapes, shadow, xpixel, ypixel, WINDOW_TACTICAL, SHAPE_GHOST, NULL, ShadowTrans);
								}
							}
						}
					}
				}
			}
		}
	}
}

/***********************************************************************************************
 * DisplayClass::Redraw_Shadow -- Draw the shadow overlay.                                     *
 *                                                                                             *
 *    This routine is called after all other tactical map rendering takes place. It draws      *
 *    the shadow map over the tactical map.                                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/01/1995 JLB : Created.                                                                 *
 *   08/06/1995 JLB : Clips the fill rect if necessary.                                        *
 *=============================================================================================*/
void DisplayClass::Redraw_Shadow_Rects(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Redraw_Shadow_Rects(void)");
#endif
	if (IsShadowPresent) {
		for (int y = -Coord_YLepton(TacticalCoord); y <= TacLeptonHeight; y += CELL_LEPTON_H) {
			for (int x = -Coord_XLepton(TacticalCoord); x <= TacLeptonWidth; x += CELL_LEPTON_W) {
				COORDINATE coord = Coord_Add(TacticalCoord, XY_Coord(x, y));
				CELL cell = Coord_Cell(coord);
				coord = Cell_Coord(cell) & 0xFF00FF00;

				/*
				**	Only cells flagged to be redraw are examined.
				*/
				if (In_View(cell) && Is_Cell_Flagged(cell)) {
					int xpixel;
					int ypixel;

					if (Coord_To_Pixel(coord, xpixel, ypixel)) {
						CellClass * cellptr = &(*this)[Coord_Cell(coord)];

						if (!cellptr->IsMapped) {
							if (!cellptr->IsVisible) {
								int ww = CELL_PIXEL_W;
								int hh = CELL_PIXEL_H;

								if (Clip_Rect(&xpixel, &ypixel, &ww, &hh, Lepton_To_Pixel(TacLeptonWidth), Lepton_To_Pixel(TacLeptonHeight)) >= 0) {
									LogicPage->Fill_Rect(TacPixelX+xpixel, TacPixelY+ypixel, TacPixelX+xpixel+ww-1, TacPixelY+ypixel+hh-1, BLACK);
								}
							}
						}
					}
				}
			}
		}
	}
}

/***********************************************************************************************
 * DisplayClass::Next_Object -- Searches for next object on display.                           *
 *                                                                                             *
 *    This utility routine is used to find the "next" object from the object specified. This   *
 *    is typically used when <TAB> is pressed and the current object shifts.                   *
 *                                                                                             *
 * INPUT:   object   -- The current object to base the "next" calculation off of.              *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the next object. If there is no objects available,       *
 *          then NULL is returned.                                                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/20/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
ObjectClass * DisplayClass::Next_Object(ObjectClass * object)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ObjectClass * DisplayClass::Next_Object(ObjectClass * object)");
#endif
	ObjectClass * firstobj = 0;
	bool foundmatch = false;

	if (!object) {
		foundmatch = true;
	}
	for (unsigned uindex = 0; uindex < Layer[LAYER_GROUND].Count(); uindex++) {
		ObjectClass * obj = Layer[LAYER_GROUND][uindex];

		/*
		**	Verify that the object can be selected by and is owned by the player.
		*/
		if (obj && obj->Is_Techno() && ((TechnoClass *)obj)->IsDiscoveredByPlayer && obj->Class_Of().IsSelectable && obj->Owner() == PlayerPtr->Class->House) {
			if (!firstobj) firstobj = obj;
			if (foundmatch) return(obj);
			if (object == obj) foundmatch = true;
		}
	}
	return(firstobj);
}


/***********************************************************************************************
 * DisplayClass::Prev_Object -- Searches for the previous object on the map.                   *
 *                                                                                             *
 *    This routine will search for the previous object. Previous is defined as the one listed  *
 *    before the specified object in the ground layer. If there is no specified object, then   *
 *    the last object in the ground layer is returned.                                         *
 *                                                                                             *
 * INPUT:   object   -- Pointer to the object that "previous" is to be defined from.           *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the object previous to the specified one.                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
ObjectClass * DisplayClass::Prev_Object(ObjectClass * object)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ObjectClass * DisplayClass::Prev_Object(ObjectClass * object)");
#endif
	ObjectClass * firstobj = 0;
	bool foundmatch = false;

	if (!object) {
		foundmatch = true;
	}
	for (int uindex = Layer[LAYER_GROUND].Count()-1; uindex >= 0; uindex--) {
		ObjectClass * obj = Layer[LAYER_GROUND][uindex];

		/*
		**	Verify that the object can be selected by and is owned by the player.
		*/
		if (obj && obj->Is_Techno() && ((TechnoClass *)obj)->IsDiscoveredByPlayer && obj->Class_Of().IsSelectable && obj->Owner() == PlayerPtr->Class->House) {
			if (!firstobj) firstobj = obj;
			if (foundmatch) return(obj);
			if (object == obj) foundmatch = true;
		}
	}
	return(firstobj);
}


/***********************************************************************************************
 * DisplayClass::Pixel_To_Coord -- converts screen coord to COORDINATE                         *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      x,y      pixel coordinates to convert                                                  *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      COORDINATE of pixel                                                                    *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/09/1994 BR : Created.                                                                  *
 *   12/06/1994 JLB : Uses map dimension variables in display class.                           *
 *   12/10/1994 JLB : Uses union to speed building coordinate value.                           *
 *=============================================================================================*/
COORDINATE DisplayClass::Pixel_To_Coord(int x, int y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("COORDINATE DisplayClass::Pixel_To_Coord(int x, int y)");
#endif
	/*
	**	Normalize the pixel coordinates to be relative to the upper left corner
	**	of the tactical map. The coordinates are expressed in leptons.
	*/
	x -= TacPixelX;
	x = Pixel_To_Lepton(x);
	y -= TacPixelY;
	y = Pixel_To_Lepton(y);

	/*
	**	If pixel coordinate is over the tactical map, then translate it into a coordinate
	**	value. If not, then just return with NULL.
	*/
	if ((unsigned)x < TacLeptonWidth && (unsigned)y < TacLeptonHeight) {
		return(Coord_Add(TacticalCoord, XY_Coord(x, y)));
	}
	return(0);
}


/***********************************************************************************************
 * DisplayClass::Calculated_Cell -- Fetch a map cell based on specified method.                *
 *                                                                                             *
 *    Find a cell meeting the specified requirements. This function is                         *
 *    used for scenario reinforcements.                                                        *
 *                                                                                             *
 * INPUT:   dir   -- Method of picking a map cell.                                             *
 *                                                                                             *
 *          house -- The house to base calculation on.                                         *
 *                                                                                             *
 * OUTPUT:  Returns with the calculated cell. If 0, then this indicates                        *
 *          that no legal cell was found.                                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/07/1992 JLB : Created.                                                                 *
 *   04/11/1994 JLB : Revamped.                                                                *
 *   05/18/1994 JLB : Converted to member function.                                            *
 *=============================================================================================*/
CELL DisplayClass::Calculated_Cell(SourceType dir, HousesType house)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("CELL DisplayClass::Calculated_Cell(SourceType dir, HousesType house)");
#endif
	CELL	cell = 0;	// Working cell number.

	while (cell == 0) {
		int x,y;
		int index;

		/*
		**	Select a candidate cell based on the desired method.
		*/
		switch (dir) {

			/*
			**	Looks for the northern most straight path shipping lane and returns
			**	the cell of one of the ends.
			*/
			case SOURCE_SHIPPING:
				for (y = 0; y < MapCellHeight; y++) {
					for (x = 0; x < MapCellWidth; x++) {
						if ((*this)[XY_Cell(MapCellX+x, MapCellY+y)].Land_Type() != LAND_WATER) break;
					}
					if (x == MapCellWidth) {
						return(XY_Cell(MapCellX+MapCellWidth, MapCellY+y));
					}
				}
				return(0);

			/*
			**	Select a map edge.
			*/
			case SOURCE_NORTH:
				index = Random_Pick(1, MapCellWidth);
				for (x = 0; x < MapCellWidth; x++) {
					cell = XY_Cell(MapCellX+((x+index)%MapCellWidth), MapCellY-1);
					if ((*this)[cell].Is_Generally_Clear() && (*this)[cell+MAP_CELL_W].Is_Generally_Clear()) break;
				}
				if (x == MapCellWidth) return(0);
				break;

			case SOURCE_EAST:
				index = Random_Pick(1, MapCellHeight);
				for (y = 0; y < MapCellHeight; y++) {
					cell = XY_Cell(MapCellX+MapCellWidth, MapCellY+((y+index)%MapCellHeight));
					if ((*this)[cell].Is_Generally_Clear() && (*this)[cell-1].Is_Generally_Clear()) break;
				}
				if (y == MapCellHeight) return(0);
				break;

			case SOURCE_SOUTH:
				index = Random_Pick(1, MapCellWidth);
				for (x = 0; x < MapCellWidth; x++) {
					cell = XY_Cell(MapCellX+((x+index)%MapCellWidth), MapCellY+MapCellHeight);
					if ((*this)[cell].Is_Generally_Clear() && (*this)[cell-MAP_CELL_W].Is_Generally_Clear()) break;
				}
				if (x == MapCellWidth) return(0);
				break;

			case SOURCE_WEST:
				index = Random_Pick(1, MapCellHeight);
				for (y = 0; y < MapCellHeight; y++) {
					cell = XY_Cell(MapCellX-1, MapCellY+((y+index)%MapCellHeight));
					if ((*this)[cell].Is_Generally_Clear() && (*this)[cell+1].Is_Generally_Clear()) break;
				}
				if (y == MapCellHeight) return(0);
				break;

			/*
			**	Drop in at a random location.
			*/
			case SOURCE_AIR:
				cell = Waypoint[WAYPT_REINF];
				if (cell < 1) {
					cell = Coord_Cell(TacticalCoord);
					return(cell);
				} else {
					if ((*this)[cell].Cell_Techno()) {
						for (int radius = 1; radius < 7; radius++) {
							CELL newcell = Coord_Cell(Coord_Scatter(Cell_Coord(cell), radius << 8, true));
							if (In_Radar(newcell) && !(*this)[newcell].Cell_Techno()) {
								cell = newcell;
								break;
							}
						}
					}
				}
				break;

			/*
			**	Dramatic entry point is somewhere on the visible screen as defined
			**	by the current tactical map position.
			*/
			case SOURCE_VISIBLE:
				cell = XY_Cell(Coord_XCell(TacticalCoord)+Random_Pick(0, Lepton_To_Cell(TacLeptonWidth)-1), Coord_YCell(TacticalCoord)+Random_Pick(0, Lepton_To_Cell(TacLeptonHeight)-1));
				if (house == PlayerPtr->Class->House && !In_Radar(cell)) {
					cell = 0;
				}
				break;

			/*
			**	Drop off near friendly base or near a friendly unit or
			**	just randomly if all else fails.
			*/
			case SOURCE_ENEMYBASE:
			case SOURCE_HOMEBASE:
				return(0);

			/*
			**	Find an unoccupied beach cell.
			*/
			case SOURCE_BEACH: {
				CELL	cells[MAP_CELL_W];
				CELL	alternate[MAP_CELL_W];
				unsigned	counter=0;

				for (x = 0; x < MapCellWidth; x++) {
					CELL	newcell = 0;

					if ((*this)[XY_Cell(x + MapCellX, MapCellHeight + MapCellY)].Land_Type() != LAND_WATER) continue;
					if ((*this)[XY_Cell(x + MapCellX, MapCellHeight + MapCellY-1)].Land_Type() != LAND_WATER) continue;
					for (y = MapCellHeight; y >= 0; y--) {
						newcell = XY_Cell(x + MapCellX, y + MapCellY);
						if ((*this)[newcell].Cell_Techno()) {
							break;
						}
						if ((*this)[newcell].Land_Type() != LAND_WATER) {
							break;
						}
					}
					LandType land = (*this)[newcell].Land_Type();
					if (( land == LAND_BEACH || land == LAND_CLEAR || land == LAND_ROAD) &&
						!(*this)[newcell].Cell_Techno() &&
						!(*this)[newcell].Cell_Terrain() &&
						!(*this)[newcell-MAP_CELL_W].Cell_Techno() &&
						!(*this)[newcell-MAP_CELL_W].Cell_Terrain() &&
						!(*this)[newcell-(MAP_CELL_W*2)].Cell_Terrain() &&
						!(*this)[newcell-(MAP_CELL_W*2)].Cell_Techno()) {

						cells[counter++] = newcell;
						if (counter >= (sizeof(cells) / sizeof(cells[0]))) {
							break;
						}
					}
				}

				/*
				**	Fixup entry list so that it doesn't come close to blocking terrain or other
				**	units.
				*/
				int counter2 = 0;
				for (int index = 1; index < counter-1; index++) {
					if (Cell_X(cells[index-1])+1 == Cell_X(cells[index]) && Cell_X(cells[index+1])-1 == Cell_X(cells[index])) {
						alternate[counter2++] = cells[index];
					}
				}

				CELL cell = 0;
				if (counter2) {
					if (counter2 < 4) {
						cell = alternate[counter2-1];
					} else {
						cell = alternate[counter2 - (counter2 / 4)];
					}
				} else {
					if (counter) {
						if (counter < 4) {
							cell = cells[counter-1];
						} else {
							cell = cells[counter - (counter / 4)];
						}
					}
				}
				if (cell) {
					if (Map.Theater == THEATER_DESERT) {
						cell += MAP_CELL_W;
					}
				}
				return(cell);
			}

			case SOURCE_OCEAN:
				cell = XY_Cell(Random_Pick(0, MapCellWidth-2)+MapCellX, MapCellHeight+MapCellY);
				break;

			default:
				return(0);
		}

		/*
		**	The selected edge cell must be unoccupied and if this is for
		**	the player, then it must be on an accessible map cell.
		*/
		cell &= 0x0FFF;
		if (cell && (*this)[cell].Cell_Techno()) {
			cell = 0;
		}
	}
	return(cell);
}


/***********************************************************************************************
 * DisplayClass::Select_These -- All selectable objects in region are selected.                *
 *                                                                                             *
 *    Use this routine to simultaneously select all objects within the coordinate region       *
 *    specified. This routine is used by the multi-select rubber band handler.                 *
 *                                                                                             *
 * INPUT:   coord1   -- Coordinate of one corner of the selection region.                      *
 *                                                                                             *
 *          coord2   -- The opposite corner of the selection region.                           *
 *                                                                                             *
 *          allowvoice -- Allow voice response from selected units. Can be disabled            *
 *                        if this is called from inside a loop.                                *
 *                                                                                             *
 *          additive -- Add units to the current selection rather than replacing it.           *
 *                                                                                             *
 *          rttifilter -- In combination with typefilter; filters on a specific object type.   *
 *                                                                                             *
 *          typefilter -- In combination with rttifilter; filters on a specific object type.   *
 *                                                                                             *
 * OUTPUT:  Returns true if any new unit was actually selected, meaning that if "allowvoice"   *
 *          was enabled, a response voice was played. If this is called from a loop, this      *
 *          can be used to conditionally disable the "allowvoice" argument in further calls.   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *   04/25/1995 JLB : Limited to non-building type.                                            *
 *   07/09/2025 MM  : Added filters, returned status.                                          *
 *=============================================================================================*/
bool DisplayClass::Select_These(COORDINATE coord1, COORDINATE coord2, bool allowvoice, bool additive, RTTIType rttifilter, int typefilter)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool DisplayClass::Select_These(COORDINATE coord1, COORDINATE coord2, bool allowvoice, bool additive, RTTIType rttifilter, int typefilter)");
#endif
	// only allow filtering if both an id and an object type are given.
	if (typefilter == -1) {
		rttifilter = RTTI_NONE;
	}
	bool selected = false;
	COORDINATE tcoord = TacticalCoord;	//Cell_Coord(TacticalCell) & 0xFF00FF00L;
	// I have a personal dislike for Coord_Add from seeing it in asm. It's way too bloated for a macro -Nyerguds
	//coord1 = Coord_Add(tcoord, coord1);
	//coord2 = Coord_Add(tcoord, coord2);

	int tx = Coord_X(tcoord);
	int ty = Coord_Y(tcoord);
	int x1 = Coord_X(coord1) + tx;
	int y1 = Coord_Y(coord1) + ty;
	int x2 = Coord_X(coord2) + tx;
	int y2 = Coord_Y(coord2) + ty;

	/*
	**	Ensure that coordinate number one represents the upper left corner
	**	and coordinate number two represents the lower right corner.
	*/
	if (x1 > x2) {
		int temp = x1;
		x1 = x2;
		x2 = temp;
	}
	if (y1 > y2) {
		int temp = y1;
		y1 = y2;
		y2 = temp;
	}
	// Nyerguds's TUC Quick Fix Patch v1.03: select-box-aircraft
	// Only unselect if Shift is not selected.
	if (!additive) {
		Unselect_All();
	}

	// If this routine is called from a loop, allow suppressing the voice response.
	AllowVoice = allowvoice;
	HousesType plh = PlayerPtr->Class->House;
	// Nyerguds's TUC Quick Fix Patch v1.03: select-box-aircraft
	// Select air units in the air. Compensate for the fact they are shown higher up than their real coordinates.
	bool filterair = rttifilter == RTTI_AIRCRAFT;
	if (rttifilter == RTTI_NONE || filterair) {
		for (int air_index = 0; air_index < Aircraft.Count(); air_index++) {
			AircraftClass * aircraft = Aircraft.Ptr(air_index);
			COORDINATE acoord = aircraft->Center_Coord();
			int x = Coord_X(acoord);
			int y = Coord_Y(acoord) - Pixel_To_Lepton(aircraft->Altitude);
			if (aircraft->Owner() == plh && aircraft->Class_Of().IsSelectable
					&& x >= x1 && x <= x2 && y >= y1 && y <= y2
					&& (!filterair || aircraft->Techno_Type_Class()->Type == typefilter)) {
				if (aircraft->Select()) {
					selected = true;
					AllowVoice = false;
				}
			}
		}
	}

	/*
	**	Sweep through all ground layer objects and select the ones within the
	**	bounding box.
	*/
	for (int index = 0; index < Layer[LAYER_GROUND].Count(); index++) {
		ObjectClass * obj = Layer[LAYER_GROUND][index];
		COORDINATE ocoord = obj->Center_Coord();
		int x = Coord_X(ocoord);
		int y = Coord_Y(ocoord);

		/*
		**	Only try to select objects that are owned by the player, are allowed to be
		**	selected, are alive, and are within the bounding box. Do not select buildings
		**	unless the type to filter is specifically set to a building type.
		*/
		RTTIType objtype = obj->What_Am_I();
		if (obj->Owner() == plh && obj->Class_Of().IsSelectable && obj->Strength > 0 &&
				(objtype != RTTI_BUILDING || rttifilter == RTTI_BUILDING) &&
				x >= x1 && x <= x2 && y >= y1 && y <= y2) {
			if (rttifilter != RTTI_NONE) {
				// If filtering out a specific unit type, first filter on the object type.
				if (objtype != rttifilter) {
					continue;
				}
				// Now skip all except those with the specified id
				int id = -1;
				if (obj->Is_Techno()) {
					id = ((TechnoClass*)obj)->Techno_Type_Class()->Type;
				}
				if (id != typefilter) {
					continue;
				}
			}
			if (obj->Select()) {
				AllowVoice = false;
				selected = true;
			}
		}
	}
	AllowVoice = true;
	return(selected);
}


/***********************************************************************************************
 * DisplayClass::Refresh_Band -- Causes all cells under the rubber band to be redrawn.         *
 *                                                                                             *
 *    Use this routine to flag all cells that are covered in some fashion by the multi-unit    *
 *    select "rubber band" to be redrawn. This is necessary whenever the rubber band changes   *
 *    size or is being removed.                                                                *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Refresh_Band(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Refresh_Band(void)");
#endif
	if (IsRubberBand) {

		/*
		**	In rubber band mode, mark all cells under the "rubber band" to be
		**	redrawn.
		*/
		int x1 = BandX+TacPixelX;
		int y1 = BandY+TacPixelY;
		int x2 = NewX+TacPixelX;
		int y2 = NewY+TacPixelY;

		if (x1 > x2) {
			int temp = x1;
			x1 = x2;
			x2 = temp;
		}
		if (y1 > y2) {
			int temp = y1;
			y1 = y2;
			y2 = temp;
		}

		CELL cell;
		for (int y = y1; y <= y2+CELL_PIXEL_H; y += CELL_PIXEL_H) {
			cell = Click_Cell_Calc(x1, Bound(y, 0, TacPixelY+Lepton_To_Pixel(TacLeptonHeight)));
			if (cell != -1) (*this)[cell].Redraw_Objects();

			cell = Click_Cell_Calc(x2, Bound(y, 0, TacPixelY+Lepton_To_Pixel(TacLeptonHeight)));
			if (cell != -1) (*this)[cell].Redraw_Objects();
		}

		for (int x = x1; x <= x2+CELL_PIXEL_W; x += CELL_PIXEL_W) {
			cell = Click_Cell_Calc(Bound(x, 0, TacPixelX+Lepton_To_Pixel(TacLeptonWidth)), y1);
			if (cell != -1) (*this)[cell].Redraw_Objects();

			cell = Click_Cell_Calc(Bound(x, 0, TacPixelX+Lepton_To_Pixel(TacLeptonWidth)), y2);
			if (cell != -1) (*this)[cell].Redraw_Objects();
		}
	}
}

/***********************************************************************************************
 * DisplayClass::Refresh_Pan -- Causes the cells under the pan indicator line to be redrawn.   *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/31/2025 MM  : Created.                                                                 *
 *=============================================================================================*/
#ifdef MOUSE_PANNING
void DisplayClass::Refresh_Pan(bool force)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Refresh_Pan(bool force)");
#endif
	if (Options.ShowPanScrollLine && (IsPanDrag || force)) {

		/*
		**	In pan mode, mark the cells under the indicator line to be redrawn.
		*/
		int x1,y1, x2,y2;
		CELL cell;
		// Should be set to more or less to (8 + MAX(TacXCells,TacYCells) * 5)
		// depending on the amount of visible cells on TacMap.
		static short OverlapLine[384 + 1];
		int overlap_count = 0;
		const int overlap_end =  sizeof(OverlapLine) / sizeof(short);
		// Guide buffer that only stores the primary line cells.
		// The maximum this can normally get to is MAX(TacXCells,TacYCells) * 2
		static short GuideOverlapLine[128 + 1];
		int guide_count = 0;
		const int guide_end =  sizeof(OverlapLine) / sizeof(short);

		// convert from screen pixels to absolute coords
		COORDINATE tcoord = XY_Coord(Pixel_To_Lepton(Lepton_To_Pixel(Coord_X(TacticalCoord))), Pixel_To_Lepton(Lepton_To_Pixel(Coord_Y(TacticalCoord))));
		COORDINATE p1 = Coord_Add(tcoord, XYPixel_Coord(PanX, PanY));
		COORDINATE p2 = Coord_Add(tcoord,XYPixel_Coord(NewPanX, NewPanY));
		// convert to absolute pixels
		x1 = Lepton_To_Pixel(Coord_X(p1));
		y1 = Lepton_To_Pixel(Coord_Y(p1));
		x2 = Lepton_To_Pixel(Coord_X(p2));
		y2 = Lepton_To_Pixel(Coord_Y(p2));
		// Build an overlap list for the line.
		if (Build_Line_Overlap_List(x1, y1, x2, y2, x1, y1, CELL_PIXEL_W, CELL_PIXEL_H, 1,
				OverlapLine, overlap_end, overlap_count,
				GuideOverlapLine, guide_end, guide_count)) {
			short const *list = &OverlapLine[0];
			cell = Coord_Cell(p1);
			while (*list != REFRESH_EOL) {
				CELL newcell = cell + *list++;
				if ((unsigned)newcell < MAP_CELL_TOTAL) {
					(*this)[newcell].Redraw_Objects();
				}
			}
			return;
		}
		// If the above failed, brute force it for the whole square.
		x1 = PanX+TacPixelX;
		y1 = PanY+TacPixelY;
		x2 = NewPanX+TacPixelX;
		y2 = NewPanY+TacPixelY;

		if (x1 > x2) {
			int temp = x1;
			x1 = x2;
			x2 = temp;
		}
		if (y1 > y2) {
			int temp = y1;
			y1 = y2;
			y2 = temp;
		}

		for (int y = y1; y <= y2+CELL_PIXEL_H; y += CELL_PIXEL_H) {
			for (int x = x1; x <= x2+CELL_PIXEL_W; x += CELL_PIXEL_W) {
				cell = Click_Cell_Calc(Bound(x, 0, TacPixelX+Lepton_To_Pixel(TacLeptonWidth)), y);
				if (cell != -1) (*this)[cell].Redraw_Objects();
			}
		}
	}
}
#endif


/***********************************************************************************************
 * DisplayClass::TacticalClass::Action -- Processes input for the tactical map.                *
 *                                                                                             *
 *    This routine handles the input directed at the tactical map. Since input, in this        *
 *    regard, includes even the presence of the mouse over the tactical map, this routine      *
 *    is called nearly every game frame. It handles adjusting the mouse shape as well as       *
 *    giving orders to units.                                                                  *
 *                                                                                             *
 * INPUT:   flags -- The gadget event flags that triggered the call to this function.          *
 *                                                                                             *
 *          key   -- A reference to the keyboard event (if any).                               *
 *                                                                                             *
 * OUTPUT:  bool; Should processing be aborted on any succeeding buttons in the chain?         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/17/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int DisplayClass::TacticalClass::Action(unsigned flags, KeyNumType & key)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int DisplayClass::TacticalClass::Action(unsigned flags, KeyNumType & key)");
#endif
	int		x,y;					// Sub cell pixel coordinates.
	bool		shadow;
	ObjectClass *object = 0;
	ActionType action = ACTION_NONE;		// Action possible with currently selected object.

	/*
	**	Set some working variables that depend on the mouse position. For the press
	**	or release event, special mouse queuing storage variables are used. Other
	**	events must use the current mouse position globals.
	*/
	if (flags & (LEFTPRESS|LEFTRELEASE|RIGHTPRESS|RIGHTRELEASE|MIDDLEPRESS|MIDDLERELEASE)) {
		x = _Kbd->MouseQX;
		y = _Kbd->MouseQY;
	} else {
		x = Get_Mouse_X();
		y = Get_Mouse_Y();
	}
	COORDINATE coord = Map.Pixel_To_Coord(x, y);
	CELL cell = Coord_Cell(coord);
//	CELL cell = Map.Click_Cell_Calc(x, y);
	if (coord) {
		shadow = (!Map[cell].IsVisible && !Debug_Unshroud);
		x -= Map.TacPixelX;
		y -= Map.TacPixelY;

		/*
		** Cause any displayed cursor to move along with the mouse cursor.
		*/
		if (cell != Map.ZoneCell) {
			Map.Set_Cursor_Pos(cell);
		}

		/*
		**	Determine the object that the mouse is currently over.
		*/
		if (!shadow) {
//			int xxx = x + Lepton_To_Pixel(Coord_XLepton(Map.TacticalCoord));
//			int yyy = y + Lepton_To_Pixel(Coord_YLepton(Map.TacticalCoord));
//			object = Map.Cell_Object(cell, xxx % CELL_PIXEL_W, yyy % CELL_PIXEL_H);
			object = Map.Close_Object(coord);

			/*
			**	Special case check to ignore cloaked object if not owned by the player.
			*/
//			if (object && object->Is_Techno() && !((TechnoClass *)object)->IsOwnedByPlayer && ((TechnoClass *)object)->Cloak == CLOAKED) {
//				object = NULL;
//			}
		}

		// Nyerguds's C&C Patch Project v1.04: Fixed priority on special mouse states.
		// Fixed priority on this, and made all cases mutually exclusive.
		int amount = CurrentObject.Count();
		if (Map.PendingObject) {
			action = ACTION_PLACE;
			if (Map.PendingObjectPtr->What_Am_I() == RTTI_BUILDING && ((BuildingClass*)Map.PendingObjectPtr)->Class->IsWall) {
				if (Map.In_Radar(cell)) {
					CellClass * cellobj = &Map[cell];
					OverlayType ovl = OverlayTypeClass::From_Name(Map.PendingObject->IniName);
					if (ovl != OVERLAY_NONE && cellobj->Overlay == ovl && cellobj->Owner == Map.PendingHouse
						&& (cellobj->OverlayData >> 4) > 0) {
						action = ACTION_PLACE_REPAIR;
					}
				}
			}
		} else if (Map.TargetingMode == SPC_ION_CANNON) {
			action = ACTION_ION;
		} else if (Map.TargetingMode == SPC_NUCLEAR_BOMB) {
			action = ACTION_NUKE_BOMB;
		} else if (Map.TargetingMode == SPC_AIR_STRIKE) {
			action = ACTION_AIR_STRIKE;
		} else if (Map.IsSellMode) {
			if (object && object->Owner() == PlayerPtr->Class->House && object->Can_Demolish()) {
				if (object->What_Am_I() == RTTI_BUILDING) {
					action = ACTION_SELL;
				} else {
					action = ACTION_SELL_UNIT;
				}
			} else {
				action = ACTION_NO_SELL;
				/*
				**	Check to see if the cursor is over an owned wall.
				*/
				CellClass * cellobj = &Map[cell];
				OverlayType ovlt = cellobj->Overlay;
				if (ovlt != OVERLAY_NONE && ovlt < OVERLAY_COUNT && cellobj->Owner == PlayerPtr->Class->House) {
					OverlayTypeClass otc = OverlayTypeClass::As_Reference(ovlt);
					/*
					**	Nyerguds's C&C Patch Project v1.04: Retrieve StructureType for wall to check Unsellable.
					**	The Overlay<->building link for walls is cached in WallStructureType.
					**	This is initialised in OverlayTypeClass::One_Time()
					*/
					if (otc.IsWall) {
						action = ACTION_SELL;
						if (otc.WallStructureType != STRUCT_NONE) {
							BuildingTypeClass const * btype = &BuildingTypeClass::As_Reference(otc.WallStructureType);
							if (btype != NULL && btype->IsUnsellable) {
								action = ACTION_NO_SELL;
							}
						}
					}
				}
			}
		} else if (Map.IsRepairMode) {
			if (object && object->Owner() == PlayerPtr->Class->House && object->Can_Repair()) {
				action = ACTION_REPAIR;
			} else {
				action = ACTION_NO_REPAIR;
			}
		} else if (amount > 0) {
			/*
			**	If there is a currently selected object, then the action to perform if
			**	the left mouse button were clicked must be determined.
			*/
			ActionType testaction = ACTION_NONE;
			if (object) {
				// Nyerguds's C&C Patch Project v1.04: Shift key always shows select cursor.
				// If shift is held over an object, ALWAYS switch to select toggle.
				bool shift = Keyboard::Down(KN_LSHIFT) || Keyboard::Down(KN_RSHIFT);
				bool alt = Keyboard::Down(KN_LALT) || Keyboard::Down(KN_RALT);
				if (shift && object->Class_Of().IsSelectable) {
					action = ACTION_TOGGLE_SELECT;
				} else {
					// Nyerguds's C&C Patch Project v1.04: Prioritize Deploy when mouse is over selected unit.
					// If a selected unit is targeted, execute from that one to test if it's a deployer.
					// This has an exception for the Alt key, to allow other units a chance to enter it.
					bool retest = true;
					if (!alt && object->Is_Techno() && ((TechnoClass *)object)->IsOwnedByPlayer && object->IsSelected) {
						action = object->What_Action(object);
						// If the action for targeting itself returned something else than "none", abort.
						if (action != ACTION_NONE) {
							retest = false;
						}
					}
					// A bit heavy perhaps, but the only way to find if anything can interact with it.
					if (retest) {
						for (int index = 0; index < amount; index++) {
							ObjectClass * tobject = CurrentObject[index];
							if (object == tobject) {
								continue;
							}
							action = tobject->What_Action(object);
							// If not an attack order in range, set flag to revert to normal Attack order.
							// If a specific action was found, abort.
							if (action != ACTION_NONE && (!alt || action != ACTION_MOVE))
								break;
						}
						// Nyerguds's C&C Patch Project v1.04: Re-test if all attacking units are in range of target.
						bool retestRange = action == ACTION_ATTACK_NOW;
						if (retestRange) {
							for (int index = 0; index < amount; index++) {
								ObjectClass * tobject = CurrentObject[index];
								if (object == tobject) {
									continue;
								}
								testaction = tobject->What_Action(object);
								// If any unit has "attack but not in range", revert to normal attack cursor.
								if (testaction == ACTION_ATTACK) {
									action = ACTION_ATTACK;
									break;
								}
							}
						}
					}
				}
			} else {
				// Nyerguds's C&C Patch Project v1.04: Find best action for no techno under cursor.
				// Keep looping until you got something else than "None" or "No move",
				// so we get a more accurate representation of all units' abilities.
				for (int index = 0; index < amount; index++) {
					testaction = CurrentObject[index]->What_Action(cell);
					if (testaction != ACTION_NONE) {
						action = testaction;
						if (testaction != ACTION_NOMOVE) {
							break;
						}
					}
				}
				// Nyerguds's C&C Patch Project v1.04: Re-test if all attacking units are in range of cell.
				if (action == ACTION_ATTACK_NOW) {
					for (int index = 0; index < amount; index++) {
						testaction = CurrentObject[index]->What_Action(cell);
						// If any unit has "attack but not in range", revert to normal attack cursor.
						if (testaction == ACTION_ATTACK) {
							action = ACTION_ATTACK;
							break;
						}
					}
				}
			}
		} else if (object && object->Class_Of().IsSelectable) {
			action = ACTION_SELECT;
		}

		/*
		**	Move any cursor displayed.
		*/
		if (cell != Map.ZoneCell) {
			Map.Set_Cursor_Pos(cell);
		}

		/*
		**	A right mouse button press cancels the current action or selection.
		*/
#ifdef MOUSE_PANNING
		/*
		**	With right mouse panning, the press only flags a tentative pan. The actual
		**	cancel/deselect happens on release, and only if no panning took place.
		*/
		if (flags & RIGHTPRESS) {
			Map.Mouse_Right_Press(x, y);
		}
#else
		if (flags & RIGHTPRESS) {
			Map.Mouse_Right_Press();
		}
#endif

		/*
		**	Make sure that if the mouse button has been released and the map doesn't know about it,
		**	then it must be informed. Do this by faking a mouse release event.
		*/
		if ((flags & LEFTUP) && Map.IsRubberBand) {
			flags |= LEFTRELEASE;
		}

#ifdef MOUSE_PANNING
		/*
		**	Make sure that if the pan button has been released and the map doesn't know about it,
		**	then it must be informed. Do this by faking a mouse release event. IsTentativePan
		**	indicates this is right mouse pan that includes a tentative phase. If panning is
		**	active without it, it is middle mouse panning.
		*/
		if (Map.IsTentativePan) {
			if ((flags & RIGHTUP)) {
				flags |= RIGHTRELEASE;
			}
		} else if (Map.IsPanDrag) {
			if ((flags & MIDDLEUP)) {
				flags |= MIDDLERELEASE;
			}
		}
#endif

		/*
		**	When the mouse buttons aren't pressed, only the mouse cursor shape is processed.
		**	The shape changes depending on what object the mouse is currently over and what
		**	object is currently selected.
		*/
		if ((flags & (LEFTUP|RIGHTUP|MIDDLEUP)) == (LEFTUP|RIGHTUP|MIDDLEUP)) {
			Map.Mouse_Left_Up(shadow, object, action, false);
		}

		/*
		**	Normal actions occur when the mouse button is released. The press event is
		**	intercepted and possible rubber-band mode is flagged.
		*/
		if (flags & LEFTRELEASE) {
			Map.Mouse_Left_Release(cell, x, y, object, action);
		}

#ifdef MOUSE_PANNING
		/*
		**	Normal actions occur when the middle mouse button is released.
		**	This disables possible pan-drag mode.
		*/
		if (flags & MIDDLERELEASE) {
			Map.Mouse_Middle_Release();
		}

		/*
		**	On right mouse button release, stop panning, or if no panning
		**	occurred, perform the cancel/deselect action.
		*/
		if (flags & RIGHTRELEASE) {
			Map.Mouse_Right_Release();
		}
#endif

		/*
		**	When the mouse is first pressed on the map, then record the mouse
		**	position so that a proper check before going into rubber band
		**	mode can be made. Rubber band mode starts when the mouse is
		**	held down and moved a certain minimum distance.
		*/
		if (flags & LEFTPRESS) {
			Map.Mouse_Left_Press(x, y);
		}
#ifdef MOUSE_PANNING
		if (flags & MIDDLEPRESS) {
			Map.Mouse_Middle_Press(x, y);
		}
#endif

		/*
		**	While the mouse is being held down, determine if rubber band mode should
		**	start. If rubber band mode is already active, then update the size
		**	and flag the map to redraw it.
		*/
		if (flags & LEFTHELD) {
			Map.Mouse_Left_Held(x, y);
		}
#ifdef MOUSE_PANNING
		if (flags & MIDDLEHELD) {
			Map.Mouse_Middle_Held(x, y);
		}
		if (flags & RIGHTHELD) {
			Map.Mouse_Right_Held(x, y);
		}
#endif
	}

	return(GadgetClass::Action(0, key));
}


/***********************************************************************************************
 * DisplayClass::Mouse_Right_Press -- Handles the right mouse button press.                    *
 *                                                                                             *
 *    This routine is called when the right mouse button is pressed. This action is supposed   *
 *    to cancel whatever mode or process is active. If there is nothing to cancel, then it     *
 *    will default to unselecting any units that might be currently selected.                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Mouse_Right_Press(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Right_Press(void)");
#endif
	if (PendingObjectPtr && PendingObjectPtr->Is_Techno()) {
		//PendingObjectPtr->Transmit_Message(RADIO_OVER_OUT);
		PendingObjectPtr = 0;
		PendingObject = 0;
		PendingHouse = HOUSE_NONE;
		Set_Cursor_Shape(0);
	} else if (IsRepairMode) {
		IsRepairMode = false;
	} else if (IsSellMode) {
		IsSellMode = false;
	} else if (TargetingMode != SPC_NONE) {
		TargetingMode = SPC_NONE;
	} else {
		Unselect_All();
	}
	Set_Default_Mouse(MOUSE_NORMAL, false);
}


/***********************************************************************************************
 * DisplayClass::Mouse_Left_Up -- Handles the left mouse "cruising" over the map.              *
 *                                                                                             *
 *    This routine is called continuously while the mouse is over the tactical map but there   *
 *    are no mouse buttons pressed. Typically, this adjusts the mouse shape and the pop-up     *
 *    help text.                                                                               *
 *                                                                                             *
 * INPUT:   shadow   -- Is the mouse hovering over shadowed terrain?                           *
 *                                                                                             *
 *          object   -- Pointer to the object that the mouse is currently over (may be NULL).  *
 *                                                                                             *
 *          action   -- This is the action that the currently selected object (if any) will    *
 *                      perform if the left mouse button were clicked at this location.        *
 *                                                                                             *
 *          held    -- The call to this function was done to update the cursor while the       *
 *                     mouse is being held down. Only perform mouse cursor actions.            *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/24/1995 JLB : Created.                                                                 *
 *   07/05/1995 JLB : Removed pop up help text for shadow and terrain after #3.                *
 *=============================================================================================*/
void DisplayClass::Mouse_Left_Up(bool shadow, ObjectClass * object, ActionType action, bool held, bool wwsmall)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Left_Up(bool shadow, ObjectClass * object, ActionType action, bool held, bool wwsmall)");
#endif
	if (!held) {
		IsTentative = false;
	}
	/*
	**	Don't allow selection of an object that is located in shadowed terrain.
	**	In fact, just show the normal move cursor in order to keep the shadowed
	**	terrain a mystery.
	*/
	if (shadow) {
		switch (action) {
			case ACTION_GUARD_AREA:
				Set_Default_Mouse(MOUSE_AREA_GUARD, wwsmall);
				break;

			case ACTION_NONE:
				Set_Default_Mouse(MOUSE_NORMAL, wwsmall);
				break;

			case ACTION_NO_SELL:
			case ACTION_SELL:
			case ACTION_SELL_UNIT:
				Set_Default_Mouse(MOUSE_NO_SELL_BACK, wwsmall);
				break;

			case ACTION_NO_REPAIR:
			case ACTION_REPAIR:
				Set_Default_Mouse(MOUSE_NO_REPAIR, wwsmall);
				break;

			case ACTION_ION:
				Set_Default_Mouse(MOUSE_ION_CANNON, wwsmall);
				break;

			case ACTION_NUKE_BOMB:
				Set_Default_Mouse(MOUSE_NUCLEAR_BOMB, wwsmall);
				break;

			case ACTION_AIR_STRIKE:
				Set_Default_Mouse(MOUSE_AIR_STRIKE, wwsmall);
				break;

			case ACTION_PLACE:
			case ACTION_PLACE_REPAIR:
				Set_Default_Mouse(MOUSE_NORMAL, wwsmall);
				break;

			case ACTION_NOMOVE:
				if (CurrentObject.Count() && CurrentObject[0]->What_Am_I() == RTTI_AIRCRAFT) {
					Set_Default_Mouse(MOUSE_NO_MOVE, wwsmall);
					break;
				}
				// Fall into next case for non aircraft object types.

			default:
				Set_Default_Mouse(MOUSE_CAN_MOVE, wwsmall);
				break;

		}
	} else {

		/*
		**	Change the mouse shape according to the default action that will occur
		**	if the mouse button were clicked at this location.
		*/
		MouseType att = MOUSE_CAN_ATTACK;
		switch (action) {
			case ACTION_TOGGLE_SELECT:
			case ACTION_SELECT:
				Set_Default_Mouse(MOUSE_CAN_SELECT, wwsmall);
				break;

			case ACTION_MOVE:
				Set_Default_Mouse(MOUSE_CAN_MOVE, wwsmall);
				break;

			case ACTION_GUARD_AREA:
				Set_Default_Mouse(MOUSE_AREA_GUARD, wwsmall);
				break;

			case ACTION_HARVEST:
				Set_Default_Mouse(MOUSE_CAN_ATTACK, wwsmall);
				break;

			case ACTION_ATTACK:
				att = !Options.NoRangeIndicator && MouseExpanded ? MOUSE_OUT_OF_RANGE : MOUSE_CAN_ATTACK;
				Set_Default_Mouse(att, wwsmall);
				break;

			case ACTION_ATTACK_NOW:
				// Nyerguds's C&C Patch Project v1.04: Show different cursor for targets in range.
				// No need to check NoRangeIndicator here; this is never returned if the range check is disabled.
				att = MouseExpanded ? MOUSE_CAN_ATTACK : MOUSE_IN_RANGE;
				Set_Default_Mouse(att, wwsmall);
				break;

			case ACTION_SABOTAGE:
				Set_Default_Mouse(MOUSE_DEMOLITIONS, wwsmall);
				break;

			case ACTION_ENTER:
			case ACTION_CAPTURE:
				Set_Default_Mouse(MOUSE_ENTER, wwsmall);
				break;

			case ACTION_NOMOVE:
				Set_Default_Mouse(MOUSE_NO_MOVE, wwsmall);
				break;

			case ACTION_NO_SELL:
				Set_Default_Mouse(MOUSE_NO_SELL_BACK, wwsmall);
				break;

			case ACTION_NO_REPAIR:
				Set_Default_Mouse(MOUSE_NO_REPAIR, wwsmall);
				break;

			case ACTION_SELF:
				Set_Default_Mouse(MOUSE_DEPLOY, wwsmall);
				break;

			// Nyerguds's C&C Patch Project v1.04: Special "can't deploy here" cursor.
			// Special case where self-targeting is acknowledged to be possible, but currently
			// unavailable due to external circumstances. Used for the MCV in nondeployable area.
			case ACTION_NO_SELF:
				Set_Default_Mouse(MOUSE_DENIED, wwsmall);
				break;

			case ACTION_REPAIR:
				Set_Default_Mouse(MOUSE_REPAIR, wwsmall);
				break;

			case ACTION_SELL_UNIT:
				Set_Default_Mouse(MOUSE_SELL_UNIT, wwsmall);
				break;

			case ACTION_SELL:
				Set_Default_Mouse(MOUSE_SELL_BACK, wwsmall);
				break;

			case ACTION_ION:
				Set_Default_Mouse(MOUSE_ION_CANNON, wwsmall);
				break;

			case ACTION_NUKE_BOMB:
				Set_Default_Mouse(MOUSE_NUCLEAR_BOMB, wwsmall);
				break;

			case ACTION_AIR_STRIKE:
				Set_Default_Mouse(MOUSE_AIR_STRIKE, wwsmall);
				break;

			case ACTION_PLACE:
				Set_Default_Mouse(MOUSE_NORMAL, wwsmall);
				break;

			case ACTION_PLACE_REPAIR:
				Set_Default_Mouse(MOUSE_SELL_BACK, wwsmall);
				break;

			default:
				Set_Default_Mouse(MOUSE_NORMAL, wwsmall);
				break;
		}
	}
	if (held) {
		return;
	}
	/*
	**	Give a generic help message when over shadow terrain.
	*/
	if (shadow) {
		// Nyerguds's C&C Patch Project v1.04: Remove beginner hints for Funpark.
		// Consider secret campaign to be for advanced players; they don't need basic hints.
		if (Scenario < 4 && GameToPlay == GAME_NORMAL && ScenPlayer != SCEN_PLAYER_JP) {
			Help_Text(TXT_SHADOW);
		} else {
			Help_Text(TXT_NONE);
		}
	} else {

		/*
		**	If the mouse is held over objects on the map, then help text may
		**	pop up that tells what the object is. This call informs the help
		**	system of the text name for the object under the mouse.
		*/
		if (object) {
			int text;
			int color = LTGREY;

			/*
			**	Fetch the appropriate background color for help text.
			*/
			if (PlayerPtr->Is_Ally(object)) {
				color = CC_GREEN;
			} else  if (object->Owner() == HOUSE_NONE || object->Owner() == HOUSE_NEUTRAL) {
				color = LTGREY;
			} else {
				color = PINK;
			}

			/*
			**	Fetch the name of the object. If it is an enemy object, then
			**	the exact identity is glossed over with a generic text.
			*/
			text = object->Full_Name();
			if (object->Is_Techno() && !Debug_Map && !PlayerPtr->Is_Ally(object)) {
				const TechnoTypeClass *ttype = ((const TechnoClass *) object)->Techno_Type_Class();
				if (!ttype->IsNominal && !ttype->IsCivilian) {
					text = object->Enemy_Name();
				}
			}
			// Nyerguds's C&C Patch Project v1.04: Allow advanced tooltips for Funpark.
			// Consider secret campaign to be for advanced players; they can see advanced hints.
			if (Scenario > 3 || object->What_Am_I() != RTTI_TERRAIN || GameToPlay != GAME_NORMAL || ScenPlayer == SCEN_PLAYER_JP) {
				Help_Text(text, -1, -1, color);
			} else {
				Help_Text(TXT_NONE);
			}
		} else {
			Help_Text(TXT_NONE);
		}
	}
}


/***********************************************************************************************
 * DisplayClass::Mouse_Left_Release -- Handles the left mouse button release.                  *
 *                                                                                             *
 *    This routine is called when the left mouse button is released over the tactical map.     *
 *    The release event is the workhorse of the game. Most actions occur at the moment of      *
 *    mouse release.                                                                           *
 *                                                                                             *
 * INPUT:   cell     -- The cell that the mouse is over.                                       *
 *                                                                                             *
 *          x,y      -- The mouse pixel coordinate.                                            *
 *                                                                                             *
 *          object   -- Pointer to the object that the mouse is over.                          *
 *                                                                                             *
 *          action   -- The action that the currently selected object (if any) will            *
 *                      perform.                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/24/1995 JLB : Created.                                                                 *
 *   03/27/1995 JLB : Handles sell and repair actions.                                         *
 *=============================================================================================*/
void DisplayClass::Mouse_Left_Release(CELL cell, int x, int y, ObjectClass * object, ActionType action, bool wwsmall)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Left_Release(CELL cell, int x, int y, ObjectClass * object, ActionType action, bool wwsmall)");
#endif
	// Nyerguds's C&C Patch Project v1.04: Fix ghost clicks that sometimes occur after rubberband.
	int tick = TickCount.Time();
	bool ghostclick = LastClickTick == tick && LastClickX == x && LastClickY == y;
	LastClickTick = tick;
	LastClickX = x;
	LastClickY = y;
	if (ghostclick) {
		return;
	}
	if (PendingObjectPtr) {

		/*
		**	Try to place the pending object onto the map.
		*/
		if (ProximityCheck && Passes_Proximity_Check(PendingObject)) {
			OutList.Add(EventClass(EventClass::PLACE, PendingObjectPtr->What_Am_I(), cell + ZoneOffset));
		} else {
			Speak(VOX_DEPLOY);
		}
		return;
	}
	if (IsRubberBand) {
		Refresh_Band();
		bool additive = Keyboard::Down(KN_LSHIFT) || Keyboard::Down(KN_RSHIFT);
		Select_These(XYPixel_Coord(BandX, BandY), XYPixel_Coord(x, y), true, additive);

		Set_Default_Mouse(MOUSE_NORMAL, wwsmall);
#ifdef NEVER
		if (CurrentObject.Count()) {
			if (CurrentObject[0]->Can_Player_Fire()) {
				Set_Default_Mouse(MOUSE_CAN_ATTACK, wwsmall);
			} else {
				Set_Default_Mouse(MOUSE_NORMAL, wwsmall);
			}
		} else {
			Set_Default_Mouse(MOUSE_NORMAL, wwsmall);
		}
#endif

		IsRubberBand = false;
		IsTentative = false;
		Map.DisplayClass::IsToRedraw = true;
		Map.Flag_To_Redraw(false);
		return;
	}

	/*
	**	Toggle the select state of the object.
	*/
	if (action == ACTION_TOGGLE_SELECT) {
		if (!object || !CurrentObject.Count() || CurrentObject[0]->Owner() != PlayerPtr->Class->House) {
			action = ACTION_SELECT;
		} else {
			if (object->IsSelected) {
				object->Unselect();
			} else {
				object->Select();
			}
		}
		IsTentative = false;
		return;
	}

	/*
	**	Selection of other object action.
	*/
	if (action == ACTION_SELECT || action == ACTION_NONE) {
		if (object && object->Class_Of().IsSelectable && !object->IsSelected) {
			Unselect_All();
			object->Select();
			Set_Default_Mouse(MOUSE_NORMAL, wwsmall);
#ifdef NEVER
			if (object->Can_Player_Fire()) {
				Set_Default_Mouse(MOUSE_CAN_ATTACK, wwsmall);
			} else {
				Set_Default_Mouse(MOUSE_NORMAL, wwsmall);
			}
#endif
		}
		IsTentative = false;
		return;
	}

	/*
	**	If an action was detected as possible, then pass this action event
	**	to all selected objects.
	*/

	// Nyerguds's C&C Patch Project v1.04: Prioritize object under cursor for self-click.
	// if the object under the cursor is in the selection, prioritize it, except if Alt is held down.
	AllowVoice = true;
	bool loopall = true;
	bool alt = Keyboard::Down(KN_LALT) || Keyboard::Down(KN_RALT);
	// Check if player clicked a deployable unit inside their selection. If so, deploy just that one thing.
	if (!alt && object && object->IsSelected && object->Is_Techno() && ((TechnoClass *)object)->IsOwnedByPlayer) {
		ActionType selfact = object->What_Action(object);
		if (selfact == ACTION_SELF || selfact == ACTION_NO_SELF) {
			object->Active_Click_With(selfact, object);
			loopall = false;
		}
	}

	/*
	**	Pass the action to all the selected objects. But first, redetermine
	**	what action that object should perform. This, seemingly redundant
	**	process, is necessary since multiple objects could be selected and each
	**	might perform a different action when the click occurs.
	*/
	// Disable loop through everything if the object under the cursor got a SELF order.
	if (loopall) {
		for (int index = 0; index < CurrentObject.Count(); index++) {
			ObjectClass * tobject = CurrentObject[index];
			if (object) {
				ActionType selfact = tobject->What_Action(object);
				// Suppress self-action in this context
				if (selfact == ACTION_SELF || selfact == ACTION_NO_SELF) {
					selfact = ACTION_NONE;
				}
				tobject->Active_Click_With(selfact, object);
			} else {
				tobject->Active_Click_With(tobject->What_Action(cell), cell);
			}
			AllowVoice = false;
		}
	}
	AllowVoice = true;

	if (action == ACTION_REPAIR && object->What_Am_I() == RTTI_BUILDING) {
		OutList.Add(EventClass(EventClass::REPAIR, object->As_Target()));
	}
	if (action == ACTION_SELL_UNIT && object) {
		switch (object->What_Am_I()) {
			case RTTI_AIRCRAFT:
			case RTTI_UNIT:
				OutList.Add(EventClass(EventClass::SELL, object->As_Target()));
				break;

			default:
				break;
		}

	}
	if (action == ACTION_SELL) {
		// Nyerguds's C&C Patch Project v1.04: Fix selling technos from walls.
		// Fix for bug allowing the sale of technos on a wall's sell-cursor.
		if (!object || (Map[cell].Overlay != OVERLAY_NONE &&
			OverlayTypeClass::As_Reference(Map[cell].Overlay).IsWall &&
			Map[cell].Owner == PlayerPtr->Class->House)) {
			OutList.Add(EventClass(EventClass::SELL, ::As_Target(cell)));
		}
		else if (object) {
			OutList.Add(EventClass(EventClass::SELL, object->As_Target()));
		}
	}
	if (action == ACTION_ION) {
		OutList.Add(EventClass(EventClass::SPECIAL_PLACE, SPC_ION_CANNON, cell));
	}
	if (action == ACTION_NUKE_BOMB) {
		OutList.Add(EventClass(EventClass::SPECIAL_PLACE, SPC_NUCLEAR_BOMB, cell));
	}
	if (action == ACTION_AIR_STRIKE) {
		OutList.Add(EventClass(EventClass::SPECIAL_PLACE, SPC_AIR_STRIKE, cell));
	}
	IsTentative = false;
}


/***********************************************************************************************
 * DisplayClass::Mouse_Left_Press -- Handles the left mouse button press.                      *
 *                                                                                             *
 *    Handle the left mouse button press while over the tactical map. If it isn't is           *
 *    repair or sell mode, then a tentative transition to rubber band mode is flagged. If the  *
 *    mouse moves a sufficient distance from this recorded position, then rubber band mode     *
 *    is officially started.                                                                   *
 *                                                                                             *
 * INPUT:   x,y   -- The mouse coordinates at the time of the press.                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Mouse_Left_Press(int x, int y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Left_Press(int x, int y)");
#endif
	if (!IsRepairMode && !IsSellMode && TargetingMode == SPC_NONE && !PendingObject) {
		IsTentative = true;
		BandX = x;
		BandY = y;
		NewX = x;
		NewY = y;
	}
}

/***********************************************************************************************
 * DisplayClass::Mouse_Left_Held -- Handles the left button held down.                         *
 *                                                                                             *
 *    This routine is called continuously while the left mouse button is held down over        *
 *    the tactical map. This handles the rubber band mode detection and dragging.              *
 *                                                                                             *
 * INPUT:   x,y   -- The mouse coordinate.                                                     *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Mouse_Left_Held(int x, int y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Left_Held(int x, int y)");
#endif
	if (IsRubberBand) {
		Set_Default_Mouse(MOUSE_NORMAL, false);
		Help_Text(TXT_NONE);
		if (x != NewX || y != NewY) {
			x = Bound(x, 0, Lepton_To_Pixel(TacLeptonWidth)-1);
			y = Bound(y, 0, Lepton_To_Pixel(TacLeptonHeight)-1);
			Refresh_Band();
			NewX = x;
			NewY = y;
			IsToRedraw = true;
			Flag_To_Redraw(false);
		}
	} else {

		/*
		**	If the mouse is still held down while a tentative extended select is possible, then
		**	check to see if the mouse has moved a sufficient distance in order to activate
		**	extended select mode.
		*/
		if (IsTentative) {

			/*
			**	The mouse must have moved a minimum distance before rubber band mode can be
			**	initiated.
			*/
			if (ABS(x - BandX) > 4 || ABS(y - BandY) > 4) {
				IsRubberBand = true;
				Set_Default_Mouse(MOUSE_NORMAL, false);
				Help_Text(TXT_NONE);
				x = Bound(x, 0, Lepton_To_Pixel(TacLeptonWidth)-1);
				y = Bound(y, 0, Lepton_To_Pixel(TacLeptonHeight)-1);
				NewX = x;
				NewY = y;
				IsToRedraw = true;
				Flag_To_Redraw(false);
			}
		}
	}
}


#ifdef MOUSE_PANNING
/***********************************************************************************************
 * DisplayClass::Mouse_Middle_Press -- Handles the middle mouse button press                   *
 *                                                                                             *
 *    This routine is called continuously while the left mouse button is held down over        *
 *    the tactical map. This handles the rubber band mode detection and dragging.              *
 *                                                                                             *
 * INPUT:   x,y   -- The mouse coordinate.                                                     *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Mouse_Middle_Press(int x, int y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Middle_Press(int x, int y)");
#endif
	if (Options.PanScrollRate && Options.PanScrollMiddle) {
		IsRubberBand = false;
		IsTentative = false;
		IsPanDrag = true;
		PanX = x;
		PanY = y;
		NewPanX = x;
		NewPanY = y;
		Refresh_Pan(false);
	}
}

/***********************************************************************************************
 * DisplayClass::Mouse_Middle_Held -- Handles the middle button held down.                     *
 *                                                                                             *
 *    This routine is called continuously while the left mouse button is held down over        *
 *    the tactical map. This handles the rubber band mode detection and dragging.              *
 *                                                                                             *
 * INPUT:   x,y   -- The mouse coordinate.                                                     *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Mouse_Middle_Held(int x, int y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Middle_Held(int x, int y)");
#endif
	if (IsPanDrag) {
		Set_Default_Mouse(MOUSE_NORMAL, false);
		Help_Text(TXT_NONE);
		if (x != NewPanX || y != NewPanY) {
			x = Bound(x, 0, Lepton_To_Pixel(TacLeptonWidth)-1);
			y = Bound(y, 0, Lepton_To_Pixel(TacLeptonHeight)-1);
			Refresh_Pan(false);
			NewPanX = x;
			NewPanY = y;
			IsToRedraw = true;
			Flag_To_Redraw(false);
		}
	}
}

/***********************************************************************************************
 * DisplayClass::Mouse_Middle_Release -- Handles the middle mouse button release.              *
 *                                                                                             *
 *    This routine is called when the middle mouse button is released over the tactical map.   *
 *    This basically just stops the panning action.                                            *
 *                                                                                             *
 * INPUT:   x,y   -- The mouse coordinate.                                                     *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/24/1995 JLB : Created.                                                                 *
 *   03/27/1995 JLB : Handles sell and repair actions.                                         *
 *=============================================================================================*/
void DisplayClass::Mouse_Middle_Release()
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Middle_Release()");
#endif
	if (Options.PanScrollRate) {
		IsPanDrag = false;
		Refresh_Pan(true);
	}
}

/***********************************************************************************************
 * DisplayClass::Mouse_Right_Press -- Handles the right mouse button press.                    *
 *                                                                                             *
 *    The right button cancels the current mode or deselects, but only on release and only if  *
 *    no panning happened. A press therefore only flags a tentative pan and records the        *
 *    position. Panning starts once the mouse has moved a minimum distance while held.         *
 *                                                                                             *
 * INPUT:   x,y   -- The mouse coordinates at the time of the press.                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *=============================================================================================*/
void DisplayClass::Mouse_Right_Press(int x, int y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Right_Press(int x, int y)");
#endif
	/*
	**	If panning is assigned to the middle button, the right button keeps its
	**	original behavior of cancelling/deselecting immediately on press.
	*/
	if (Options.PanScrollMiddle) {
		Mouse_Right_Press();
		return;
	}

	/*
	**	Ignore if another pan or rubber band is already in progress.
	*/
	if (!IsPanDrag && !IsRubberBand) {
		IsTentativePan = true;
		PanX = x;
		PanY = y;
		NewPanX = x;
		NewPanY = y;
	}
}

/***********************************************************************************************
 * DisplayClass::Mouse_Right_Held -- Handles the right button held down.                       *
 *                                                                                             *
 *    Starts panning when the mouse moves far enough from the press position, and updates      *
 *    the pan while it is active.                                                              *
 *                                                                                             *
 * INPUT:   x,y   -- The mouse coordinate.                                                     *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *=============================================================================================*/
void DisplayClass::Mouse_Right_Held(int x, int y)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Right_Held(int x, int y)");
#endif
	if (!IsTentativePan) {
		return;
	}
	if (IsPanDrag) {
		Mouse_Middle_Held(x, y);
	} else if (Options.PanScrollRate && (ABS(x - PanX) > 4 || ABS(y - PanY) > 4)) {
		IsRubberBand = false;
		IsTentative = false;
		IsPanDrag = true;
		Set_Default_Mouse(MOUSE_NORMAL, false);
		Help_Text(TXT_NONE);
		NewPanX = Bound(x, 0, Lepton_To_Pixel(TacLeptonWidth)-1);
		NewPanY = Bound(y, 0, Lepton_To_Pixel(TacLeptonHeight)-1);
		Refresh_Pan(false);
		IsToRedraw = true;
		Flag_To_Redraw(false);
	}
}

/***********************************************************************************************
 * DisplayClass::Mouse_Right_Release -- Handles the right mouse button release.                *
 *                                                                                             *
 *    If panning was active, it just stops. Otherwise this was a plain click, so the normal    *
 *    right click action (cancel mode or deselect all) is performed.                           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *=============================================================================================*/
void DisplayClass::Mouse_Right_Release()
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Mouse_Right_Release()");
#endif
	if (IsTentativePan) {
		bool panned = IsPanDrag;
		IsTentativePan = false;
		if (panned) {
			Mouse_Middle_Release();
		} else {
			Mouse_Right_Press();
		}
	}
}
#endif


/***********************************************************************************************
 * DisplayClass::Set_Tactical_Position -- Sets the tactical view position.                     *
 *                                                                                             *
 *    This routine is used to set the tactical view position. The requested position is        *
 *    clipped to the map dimensions as necessary.                                              *
 *                                                                                             *
 * INPUT:   coord -- The coordinate desired for the upper left corner.                         *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/13/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Set_Tactical_Position(COORDINATE coord)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Set_Tactical_Position(COORDINATE coord)");
#endif
	/*
	**	Bound the desired location to fit the legal map edges.
	*/
	int xx = Coord_X(coord) - Cell_To_Lepton(MapCellX);
	int yy = Coord_Y(coord) - Cell_To_Lepton(MapCellY);

	Confine_Rect(&xx, &yy, TacLeptonWidth, TacLeptonHeight, Cell_To_Lepton(MapCellWidth), Cell_To_Lepton(MapCellHeight));
	coord = XY_Coord(xx + Cell_To_Lepton(MapCellX), yy + Cell_To_Lepton(MapCellY));

	if (ScenarioInit) {
		TacticalCoord = coord;
	}
	DesiredTacticalCoord = coord;
	IsToRedraw = true;
	Flag_To_Redraw(false);
}


/***********************************************************************************************
 * DisplayClass::Compute_Start_Pos -- Computes player's start pos from unit coords.            *
 *                                                                                             *
 * Use this function in multiplayer games, to compute the scenario starting Tactical Pos.      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/28/1995 JLB : Commented.                                                               *
 *   06/26/1995 JLB : Fixed building loop.                                                     *
 *=============================================================================================*/
void DisplayClass::Compute_Start_Pos(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Compute_Start_Pos(void)");
#endif
	/*
	**	Find the summation cell-x & cell-y for all the player's units, infantry,
	**	and buildings.  Buildings are weighted so that they count 16 times more
	**	than units or infantry.
	*/
	long x = 0;
	long y = 0;
	long num = 0;
	int i;
	for (i = 0; i < Infantry.Count(); i++) {
		InfantryClass * infp = Infantry.Ptr(i);
		if (!infp->IsInLimbo && infp->House == PlayerPtr) {
			x += (long)Coord_XCell (infp->Coord);
			y += (long)Coord_YCell (infp->Coord);
			num++;
		}
	}

	for (i = 0; i < Units.Count(); i++) {
		UnitClass * unitp = Units.Ptr(i);
		if (!unitp->IsInLimbo && unitp->House == PlayerPtr) {
			x += (long)Coord_XCell (unitp->Coord);
			y += (long)Coord_YCell (unitp->Coord);
			num++;
		}
	}

	for (i = 0; i < Buildings.Count(); i++) {
		BuildingClass * bldgp = Buildings.Ptr(i);
		if (!bldgp->IsInLimbo && bldgp->House == PlayerPtr) {
			x += (((long)Coord_XCell (bldgp->Coord)) << 4);
			y += (((long)Coord_YCell (bldgp->Coord)) << 4);
			num += 16;
		}
	}

	/*
	**	Divide each coord by 'num' to compute the average value
	*/
	if (num > 0) {
		x /= num;
	} else {
		x = 0;
	}

	if (num > 0) {
		y /= num;
	} else {
		y = 0;
	}

	/*
	**	Since the TacticalCell (starting cell) represents the screen's upper-left
	**	corner, adjust for that.
	*/
	x -= (Lepton_To_Cell(TacLeptonWidth) / 2);
	y -= (Lepton_To_Cell(TacLeptonHeight) / 2);

	/*
	**	Clip the computed x,y cell coords to the map's size.
	*/
	if (x < MapCellX) {
		x = MapCellX;
	}
	if (x + Lepton_To_Cell(TacLeptonWidth) > MapCellX + MapCellWidth) {
		x = MapCellX + MapCellWidth - Lepton_To_Cell(TacLeptonWidth);
	}

	if (y < MapCellY) {
		y = MapCellY;
	}
	if (y + Lepton_To_Cell(TacLeptonHeight) > MapCellY + MapCellHeight) {
		y = MapCellY + MapCellHeight - Lepton_To_Cell(TacLeptonHeight);
	}

	/*
	**	Set our TacticalCell
	*/
	Set_Tactical_Position(Cell_Coord(XY_Cell(x, y)));
	for (int index = 0; index < sizeof(Views)/sizeof(Views[0]); index++) {
		Views[index] = Coord_Cell(TacticalCoord);
	}
}


/***********************************************************************************************
 * DisplayClass::Sell_Mode_Control -- Controls the sell mode.                                  *
 *                                                                                             *
 *    This routine will control the sell mode for the player.                                  *
 *                                                                                             *
 * INPUT:   control  -- The mode to set the sell state to.                                     *
 *                      0  = Turn sell mode off.                                               *
 *                      1  = Turn sell mode on.                                                *
 *                      -1 = Toggle sell mode.                                                 *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Sell_Mode_Control(int control)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Sell_Mode_Control(int control)");
#endif
	bool mode = IsSellMode;
	switch (control) {
		case 0:
			mode = false;
			break;

		case -1:
			mode = (IsSellMode == false);
			break;

		case 1:
			mode = true;
			break;
	}

	if (mode != IsSellMode) {
		if (mode && PlayerPtr->BScan) {
			IsRepairMode = false;
			TargetingMode = SPC_NONE;
			PendingObjectPtr = 0;
			PendingObject = 0;
			PendingHouse = HOUSE_NONE;
			Set_Cursor_Shape(0);
			IsSellMode = true;
			Unselect_All();
		} else {
			IsSellMode = false;
			Revert_Mouse_Shape();
		}
	}
}


/***********************************************************************************************
 * DisplayClass::Repair_Mode_Control -- Controls the repair mode.                              *
 *                                                                                             *
 *    This routine is used to control the repair mode for the player.                          *
 *                                                                                             *
 * INPUT:   control  -- The mode to set the repair to.                                         *
 *                      0 = Turn repair off.                                                   *
 *                      1 = Turn repair on.                                                    *
 *                      -1= Toggle repair state.                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Repair_Mode_Control(int control)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Repair_Mode_Control(int control)");
#endif
	bool mode = IsRepairMode;
	switch (control) {
		case 0:
			mode = false;
			break;

		case -1:
			mode = (IsRepairMode == false);
			break;

		case 1:
			mode = true;
			break;
	}

	if (mode != IsRepairMode) {
		if (mode && PlayerPtr->BScan) {
			IsSellMode = false;
			TargetingMode = SPC_NONE;
			PendingObjectPtr = 0;
			PendingObject = 0;
			PendingHouse = HOUSE_NONE;
			Set_Cursor_Shape(0);
			IsRepairMode = true;
			Unselect_All();
		} else {
			IsRepairMode = false;
			Revert_Mouse_Shape();
		}
	}
}


/***********************************************************************************************
 * DisplayClass::In_View -- Determines if cell is visible on screen.                           *
 *                                                                                             *
 *    Use this routine to determine if the specified cell is visible on                        *
 *    the display. This is a useful fact, since many display operations                        *
 *    can be skipped if the cell is not visible.                                               *
 *                                                                                             *
 * INPUT:   cell  -- The cell number to check.                                                 *
 *                                                                                             *
 * OUTPUT:  bool; Is this cell visible on the display?                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   04/30/1994 JLB : Created.                                                                 *
 *   04/30/1994 JLB : Converted to member function.                                            *
 *=============================================================================================*/
bool DisplayClass::In_View(register CELL cell)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool DisplayClass::In_View(register CELL cell)");
#endif
	COORDINATE coord = Cell_Coord(cell) & 0xFF00FF00L;
	COORDINATE tcoord = TacticalCoord & 0xFF00FF00L;

	if ((unsigned)(Coord_X(coord) - Coord_X(tcoord)) > TacLeptonWidth+255) return(false);
	if ((unsigned)(Coord_Y(coord) - Coord_Y(tcoord)) > TacLeptonHeight+255) return(false);
	return(true);

#ifdef OBSOLETE
	int fudgex = Coord_XLepton(TacticalCoord) ? -1 : 0;
	int fudgey = Coord_YLepton(TacticalCoord) ? -1 : 0;
	if ((unsigned)(Cell_X(cell)-Coord_XCell(TacticalCoord)) > Lepton_To_Cell(TacLeptonWidth)+fudgex) return(false);
	if ((unsigned)(Cell_Y(cell)-Coord_YCell(TacticalCoord)) > Lepton_To_Cell(TacLeptonHeight)+fudgey) return(false);
	return(true);
#endif

#ifdef OBSOLETE
	cell -= TacticalCell;

	if (Cell_X(cell) >= TacWidth + (TacPartialX ? 1 : 0)) return(false);
	if (Cell_Y(cell) >= TacHeight + (TacPartialY ? 1 : 0)) return(false);
	return(true);
#endif
}


COORDINATE DisplayClass::Closest_Free_Spot(COORDINATE coord, bool any) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("COORDINATE DisplayClass::Closest_Free_Spot(COORDINATE coord, bool any) const");
#endif
	if (coord & MAP_COORDS_TEST) {
		return(0x00800080);
	}
	return (*this)[Coord_Cell(coord)].Closest_Free_Spot(coord, any);
}


bool DisplayClass::Is_Spot_Free(COORDINATE coord) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool DisplayClass::Is_Spot_Free(COORDINATE coord) const");
#endif
	if (coord & MAP_COORDS_TEST) {
		return(0x00800080);
	}
	return (*this)[Coord_Cell(coord)].Is_Spot_Free(CellClass::Spot_Index(coord));
}


/***********************************************************************************************
 * DisplayClass::Center_Map -- Centers the map about the currently selected objects            *
 *                                                                                             *
 *    This routine will average the position of all the selected objects and then center       *
 *    the map about those objects.                                                             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   The map position changes by this routine.                                       *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/22/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void DisplayClass::Center_Map(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void DisplayClass::Center_Map(void)");
#endif
	if (CurrentObject.Count()) {
		unsigned x = 0;
		unsigned y = 0;

		for (int index = 0; index < CurrentObject.Count(); index++) {
			COORDINATE coord = CurrentObject[index]->Center_Coord();

			x += Coord_X(coord);
			y += Coord_Y(coord);
		}

		x /= CurrentObject.Count();
		y /= CurrentObject.Count();
		Set_Tactical_Position(XY_Coord(x - (TacLeptonWidth/2), y - (TacLeptonHeight/2)));
	}
}
