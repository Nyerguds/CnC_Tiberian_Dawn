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

/* $Header:   F:\projects\c&c\vcs\code\anim.cpv   2.18   16 Oct 1995 16:48:48   JOE_BOSTIC  $ */
/***********************************************************************************************
 ***             C O N F I D E N T I A L  ---  W E S T W O O D   S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Dune                                                         *
 *                                                                                             *
 *                    File Name : ANIM.CPP                                                     *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : June 3, 1991                                                 *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   AnimClass::AI -- This is the low level anim processor.                                    *
 *   AnimClass::Adjust_Coord -- Adjusts anim coordinates                                       *
 *   AnimClass::AnimClass -- The constructor for animation objects.                            *
 *   AnimClass::As_Target -- Converts the animation into a target value.                       *
 *   AnimClass::Attach_To -- Attaches animation to object specified.                           *
 *   AnimClass::Center_Coord -- Determine center of animation.                                 *
 *   AnimClass::Detach -- Remove animation if attached to target.                              *
 *   AnimClass::Draw_It -- Draws the animation at the location specified.                      *
 *   AnimClass::In_Which_Layer -- Determines what render layer the anim should be in.          *
 *   AnimClass::Init -- Performs pre-scenario initialization.                                  *
 *   AnimClass::Mark -- Signals to map that redrawing is necessary.                            *
 *   AnimClass::Middle -- Processes any middle events.                                         *
 *   AnimClass::Occupy_List -- Determines the occupy list for the animation.                   *
 *   AnimClass::Overlap_List -- Determines the overlap list for the animation.                 *
 *   AnimClass::Render -- Draws an animation object.                                           *
 *   AnimClass::Sort_Y -- Returns with the sorting coordinate for the animation.               *
 *   AnimClass::Start -- Processes initial animation side effects.                             *
 *   AnimClass::delete -- Returns an anim object back to the free pool.                        *
 *   AnimClass::new -- Allocates an anim object from the pool.                                 *
 *   AnimClass::~AnimClass -- Destructor for anim objects.                                     *
 *   AnimClass::Validate -- validates anim pointer                                             *
 *   Has_Attached_Anim -- Tests if an object has specific animations attached to it.           *
 *   Shorten_Attached_Anims -- Reduces attached animation durations.                           *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include	"function.h"

// Maximum amount of cells in the overlap list for laser beams.
// The maximum this can normally get to is (8 + MAX(MAP_CELL_W,MAP_CELL_H) * 5).
// Rounded to MAX(MAP_CELL_W,MAP_CELL_H) * 6 for this.
#define LASER_OVERLAP_MAX 384

// Maximum amount of cells in the overlap list for laser beams.
// The maximum this can normally get to is MAX(MAP_CELL_W,MAP_CELL_H) * 2
#define LASER_OVERLAP_LINE_MAX 128

/*
** This contains the value of the Virtual Function Table Pointer
*/
void * AnimClass::VTable;


/***********************************************************************************************
 * AnimClass::Validate -- validates anim pointer                                               *
 *                                                                                             *
 * INPUT:   none.                                                                              *
 *                                                                                             *
 * OUTPUT:  1 = ok, 0 = error                                                                  *
 *                                                                                             *
 * WARNINGS:   none.                                                                           *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/09/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
#ifdef CHEAT_KEYS
int AnimClass::Validate(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int AnimClass::Validate(void) const");
#endif
	int num;

	num = Anims.ID(this);
	if (num < 0 || num >= ANIM_MAX) {
		Validate_Error("ANIM");
		return (0);
	}
	else
		return (1);
}
#else
#define	Validate()
#endif


/***********************************************************************************************
 * Has_Attached_Anim -- Checks if the object has an animation attached.                        *
 *                                                                                             *
 *    This routine is used to avoid duplicating animations that should only exist once. It     *
 *    can also be used as a more accurate check instead of the cached IsAnimAttached member.   *
 *    Has_Attached_Anim - Created for Nyerguds's C&C Patch Project v1.04.                      *
 *                                                                                             *
 * INPUT:   obj   -- Pointer to the object of which to check if it has attached animations.    *
 *                                                                                             *
 *          animtype -- type of animation to look for. Use ANIM_NONE to disable filtering.     *
 *                                                                                             *
 *          notdying -- if true, animations with their loop count set to 0 are considered      *
 *                       "dying" and ignored as valid matches since they will end soon.        *
 *                                                                                             *
 * OUTPUT:  none.                                                                              *
 *                                                                                             *
 * WARNINGS:   none.                                                                           *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/17/2025 MM  : Created.                                                                 *
 *=============================================================================================*/
bool Has_Attached_Anim(ObjectClass * obj, AnimType animtype, bool notdying)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool Has_Attached_Anim(ObjectClass * obj, AnimType animtype, bool notdying)");
#endif
	if (obj && animtype != ANIM_NONE) {
		for (int index = 0; index < Anims.Count(); index++) {
			AnimClass & anim = *Anims.Ptr(index);
			if (anim.Object == obj && (animtype == ANIM_NONE || anim == animtype)) {
				if (anim.Loops == 0 && notdying) {
					continue;
				}
				return(true);
			}
		}
	}
	return(false);
}

/***********************************************************************************************
 * Shorten_Attached_Anims -- Reduces attached animation durations.                             *
 *                                                                                             *
 *    This routine is used to reduce the amount of time any attached animations will process.  *
 *    Typical use of this is when an object is on fire and the object should now be destroyed  *
 *    but the attached animations are to run until completion before destruction can follow.   *
 *    This routine will make the animation appear to run its course, but in as short of time   *
 *    as possible. The shortening effect is achieved by reducing the number of times the       *
 *    animation will loop.                                                                     *
 *                                                                                             *
 * INPUT:   obj   -- Pointer to the object that all attached animations will be processed.     *
 *                                                                                             *
 *          animtype -- type of animation to look for. ANIM_NONE disables filtering.           *
 *                                                                                             *
 * OUTPUT:  none.                                                                              *
 *                                                                                             *
 * WARNINGS:   none.                                                                           *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/11/1994 JLB : Created.                                                                 *
 *   06/17/2025 MM  : Added filter.                                                            *
 *=============================================================================================*/
void Shorten_Attached_Anims(ObjectClass * obj, AnimType animtype)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void Shorten_Attached_Anims(ObjectClass * obj, AnimType animtype)");
#endif
	if (obj) {
		for (int index = 0; index < Anims.Count(); index++) {
			AnimClass & anim = *Anims.Ptr(index);
			// Nyerguds's C&C Patch Project v1.04: Filter on anim type to shorten.
			if (anim.Object == obj && (animtype == ANIM_NONE || anim == animtype)) {
				anim.Loops = 0;
			}
		}
	}
}


/***********************************************************************************************
 * AnimClass::Sort_Y -- Returns with the sorting coordinate for the animation.                 *
 *                                                                                             *
 *    This routine is used by the sorting system. Animations that are located in the ground    *
 *    layer will be sorted by this the value returned from this function.                      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the sort coordinate to use for this animation.                        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/17/1994 JLB : Created.                                                                 *
 *   12/15/1994 JLB : Handles flat anims (infantry decay anims).                               *
 *=============================================================================================*/
COORDINATE AnimClass::Sort_Y(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("COORDINATE AnimClass::Sort_Y(void) const");
#endif
	Validate();
	if (Object) {
		// Nyerguds's C&C Patch Project v1.04: Fixed overlap on oil derrick flame.
		if (*this == ANIM_OILFIELD_BURN) {
			return(Coord_Add(Center_Coord(), XYP_COORD(-12, 20)));
		}
		return(Coord_Add(Object->Sort_Y(), 0x00010000L));
	}
	if (*this == ANIM_MOVE_FLASH) {
		return(Coord_Add(Center_Coord(), XYP_COORD(0, -24)));
	}
	if (*this == ANIM_LZ_SMOKE) {
		return(Coord_Add(Center_Coord(), XYP_COORD(0, 14)));
	}
	return(Coord);
}


/***********************************************************************************************
 * AnimClass::Center_Coord -- Determine center of animation.                                   *
 *                                                                                             *
 *    This support function will return the "center" of the animation. The actual coordinate   *
 *    of the animation may be dependent on if the the animation is attached to an object.      *
 *    In such a case, it must factor in the object's location.                                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the coordinate of the center of the animation. The coordinate is in real   *
 *          game coordinates -- taking into consideration if the animation is attached.        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/19/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
COORDINATE AnimClass::Center_Coord(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("COORDINATE AnimClass::Center_Coord(void) const");
#endif
	Validate();
	if (Object) {
		return(Coord_Add(Coord, Object->Center_Coord()));
	}
	return(Coord);
}


/***********************************************************************************************
 * AnimClass::Render -- Draws an animation object.                                             *
 *                                                                                             *
 *    This is the working routine that renders the animation shape. It gets called once        *
 *    per animation per frame. It needs to be fast.                                            *
 *                                                                                             *
 * INPUT:   bool; Should the animation be rendered in spite of render flag?                    *
 *                                                                                             *
 * OUTPUT:  bool; Was the animation rendered?                                                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool AnimClass::Render(bool forced)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool AnimClass::Render(bool forced)");
#endif
	Validate();
	if (Delay) return(false);
	IsToDisplay = true;
	return(ObjectClass::Render(forced));
}


/***********************************************************************************************
 * AnimClass::Draw_It -- Draws the animation at the location specified.                        *
 *                                                                                             *
 *    This routine is used to render the animation object at the location specified. This is   *
 *    how the map imagery gets updated.                                                        *
 *                                                                                             *
 * INPUT:   x,y      -- The pixel coordinates to draw the animation at.                        *
 *                                                                                             *
 *          window   -- The to base the draw coordinates upon.                                 *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/24/1994 JLB : Created.                                                                 *
 *   05/19/1995 JLB : Added white translucent effect.                                          *
 *=============================================================================================*/
#pragma off (unreferenced)
void AnimClass::Draw_It(int x, int y, WindowNumberType window)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void AnimClass::Draw_It(int x, int y, WindowNumberType window)");
#endif
	Validate();
	// Nyerguds's C&C Patch Project v1.04: Draw the laser beam as animation.
	if (Class->IsLaser && (LaserEndTarget != TARGET_NONE || LaserEnd != 0L)) {
		// Cache these for the refresh logic.
		LaserStart = Center_Coord();
		if (LaserEndTarget != TARGET_NONE) {
			LaserEnd = As_Coord(LaserEndTarget);
		}
		Draw_Laser(LaserStart, LaserEnd, LaserColorMain, LaserColorEdge, window);
		return;
	}

	if (!IsInvisible) {
		void const * shapefile = Class->Get_Image_Data();
		if (shapefile) {
			void const * transtable = NULL;
			int shapenum = Class->Start + Fetch_Stage();
			void const * remap = NULL;

			/*
			**	Some animations require special fixups.
			*/
			if (Class->Type == ANIM_ION_CANNON) {
					y -= Get_Build_Frame_Height(shapefile) >> 1;
					y += 12;
			}

			// Nyerguds's C&C Patch Project v1.04: Un-hardcoded translucency.
			// transtable exceptions were migrated to the data, as the "Translucency" setting.
#ifdef NYERPATCH_OBSOLETE
			switch (Class->Type) {
				case ANIM_ION_CANNON:
					y -= Get_Build_Frame_Height(shapefile) >> 1;
					y += 12;
					break;

				case ANIM_RAPT_DIE:
				case ANIM_STEG_DIE:
				case ANIM_TREX_DIE:
				case ANIM_TRIC_DIE:
				case ANIM_ATOM_BLAST:
					transtable = Map.UnitShadow;
					break;
			}

			if (!transtable && Class->IsWhiteTrans) transtable = Map.WhiteTranslucentTable;
			if (!transtable && Class->IsTranslucent) transtable = Map.TranslucentTable;
#endif

			// Nyerguds's C&C Patch Project v1.04: Translucent tables support.
			// Added support for all translucent tables available in DisplayClass.
			/*
			**	If the translucent table hasn't been determined yet, then check to see if it
			**	should use the white or normal translucent tables.
			*/
			if (Class->Translucency != TRANS_NONE) {
				transtable = Map.TranslucencyTables[Class->Translucency];
			}
			/*
			**	Set the shape flags to properly take into account any fading or ghosting
			**	table necessary.
			*/
			ShapeFlags_Type flags = SHAPE_CENTER|SHAPE_WIN_REL;

		// MM 20250701: Disabled; this does nothing, and is not used anywhere at all
#ifdef NYERPATCH_OBSOLETE
			if (IsAlternate) {
				flags = flags | SHAPE_FADING;
				remap = Map.RemapTables[HOUSE_GOOD][0];
			}
#endif
			if (transtable) flags = flags | SHAPE_GHOST;

			/*
			**	Draw the animation shape.
			*/
			CC_Draw_Shape(shapefile, shapenum, x, y, window, flags, remap, transtable);
		}
	}
}


/***********************************************************************************************
 * AnimClass::Mark -- Signals to map that redrawing is necessary.                              *
 *                                                                                             *
 *    This routine is used by the animation logic system to inform the map that the cells      *
 *    under the animation must be rerendered.                                                  *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool AnimClass::Mark(MarkType mark)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool AnimClass::Mark(MarkType mark)");
#endif
	Validate();
	if (ObjectClass::Mark(mark)) {
		Map.Refresh_Cells(Coord_Cell(Center_Coord()), Overlap_List());
		ObjectClass::Mark(mark);
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * AnimClass::Overlap_List -- Determines the overlap list for the animation.                   *
 *                                                                                             *
 *    Use this routine to fetch the overlap list for the animation. This overlap list is the   *
 *    cells that this animation spills over.                                                   *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns a pointer to the overlap list for this particular instance of the          *
 *          animation.                                                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
short const * AnimClass::Overlap_List(bool /*redraw*/) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("short const * AnimClass::Overlap_List(bool /*redraw*/) const");
#endif
	Validate();
	static short const OverlapN[] = {0, -MAP_CELL_W, -(MAP_CELL_W+1), -(MAP_CELL_W-1), -(2*MAP_CELL_W), -(2*MAP_CELL_W-1), -(2*MAP_CELL_W+1), REFRESH_EOL};
	static short const OverlapNW[] = {0, -1, -MAP_CELL_W, -(MAP_CELL_W+1), -(MAP_CELL_W+2), -(MAP_CELL_W*2+2), -(MAP_CELL_W*2+1), REFRESH_EOL};
	static short const OverlapW[] = {0, -1, -2, -(MAP_CELL_W+1), -(MAP_CELL_W+2), REFRESH_EOL};
	static short const OverlapSW[] = {0, -1, MAP_CELL_W, (MAP_CELL_W-1), (MAP_CELL_W-2), (MAP_CELL_W*2-2), (MAP_CELL_W*2-1), REFRESH_EOL};
	static short const OverlapS[] = {0, MAP_CELL_W-1, MAP_CELL_W, MAP_CELL_W+1, 2*MAP_CELL_W+1, 2*MAP_CELL_W, 2*MAP_CELL_W-1, REFRESH_EOL};
	static short const OverlapSE[] = {0, 1, MAP_CELL_W, (MAP_CELL_W+1), (MAP_CELL_W+2), (MAP_CELL_W*2+2), (MAP_CELL_W*2+1), REFRESH_EOL};
	static short const OverlapE[] = {0, 1, 2, -(MAP_CELL_W-1), -(MAP_CELL_W-2), REFRESH_EOL};
	static short const OverlapNE[] = {0, 1, -MAP_CELL_W, -(MAP_CELL_W-1), -(MAP_CELL_W-2), -(MAP_CELL_W*2-2), -(MAP_CELL_W*2-1), REFRESH_EOL};
	static short const OverlapIon[] = {
		(-MAP_CELL_W * 7) - 1, (-MAP_CELL_W * 7), (-MAP_CELL_W * 7) + 1,
		(-MAP_CELL_W * 6) - 1, (-MAP_CELL_W * 6), (-MAP_CELL_W * 6) + 1,
		(-MAP_CELL_W * 5) - 1, (-MAP_CELL_W * 5), (-MAP_CELL_W * 5) + 1,
		(-MAP_CELL_W * 4) - 1, (-MAP_CELL_W * 4), (-MAP_CELL_W * 4) + 1,
		(-MAP_CELL_W * 3) - 1, (-MAP_CELL_W * 3), (-MAP_CELL_W * 3) + 1,
		(-MAP_CELL_W * 2) - 1, (-MAP_CELL_W * 2), (-MAP_CELL_W * 2) + 1,
		(-MAP_CELL_W * 1) - 1, (-MAP_CELL_W * 1), (-MAP_CELL_W * 1) + 1,
		(-MAP_CELL_W * 0) - 1, (-MAP_CELL_W * 0), (-MAP_CELL_W * 0) + 1,
 		REFRESH_EOL
	};

	static short const OverlapAtom[] = {
		(-MAP_CELL_W * 2) - 1, (-MAP_CELL_W * 2), (-MAP_CELL_W * 2) + 1,
		(-MAP_CELL_W * 1) - 1, (-MAP_CELL_W * 1), (-MAP_CELL_W * 1) + 1,
		(-MAP_CELL_W * 0) - 1, (-MAP_CELL_W * 0), (-MAP_CELL_W * 0) + 1,
		( MAP_CELL_W * 1) - 1, ( MAP_CELL_W * 1), ( MAP_CELL_W * 1) + 1,
		( MAP_CELL_W * 2) - 1, ( MAP_CELL_W * 2), ( MAP_CELL_W * 2) + 1,
 		REFRESH_EOL
	};

	// Nyerguds's C&C Patch Project v1.04: Draw the laser beam as animation.
	if (Class->IsLaser) {
		return Get_Laser_Overlap();
	}

	// Nyerguds's C&C Patch Project v1.04: Directional animations.
	if (Class->IsDirectionalRefresh) {
		switch (Class->Facing) {
			case DIR_N:
				return(OverlapN);
			case DIR_NE:
				return(OverlapNE);
			case DIR_E:
				return(OverlapE);
			case DIR_SE:
				return(OverlapSE);
			case DIR_S:
				return(OverlapS);
			case DIR_SW:
				return(OverlapSW);
			case DIR_W:
				return(OverlapW);
			case DIR_NW:
				return(OverlapNW);
		}
	}

	switch (Class->Type) {
		case ANIM_ION_CANNON:
			return(OverlapIon);
		case ANIM_ATOM_BLAST:
			return(OverlapAtom);
	}
	return(Coord_Spillage_List(Center_Coord(), Class->Size));
}


/***********************************************************************************************
 * AnimClass::Occupy_List -- Determines the occupy list for the animation.                     *
 *                                                                                             *
 *    Animations always occupy only the cell that their center is located over. As such, this  *
 *    routine always returns a simple (center cell) occupation list.                           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the occupation list for the animation.                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
short const * AnimClass::Occupy_List(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("short const * AnimClass::Occupy_List(void) const");
#endif
	Validate();
	static short _simple[] = {REFRESH_EOL};

	return(_simple);
}


/***********************************************************************************************
 * AnimClass::Init -- Performs pre-scenario initialization.                                    *
 *                                                                                             *
 *    This routine is used to initialize the animation system prior to a scenario being loaded *
 *    or reloaded. It effectively removes all animations from the system.                      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void AnimClass::Init(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void AnimClass::Init(void)");
#endif
	AnimClass *ptr;

	Anims.Free_All();

	ptr = new AnimClass();
	VTable = ((void **)(((char *)ptr) + sizeof(AbstractClass) - 4))[0];
	delete ptr;
}


/***********************************************************************************************
 * AnimClass::new -- Allocates an anim object from the pool.                                   *
 *                                                                                             *
 *    This routine is used to allocate a free anim class object from the preallocated pool     *
 *    in the near heap. If there are no free animation objects, then null is returned.         *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to a free anim object.                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void *AnimClass::operator new(size_t)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void *AnimClass::operator new(size_t)");
#endif
	void * ptr = Anims.Allocate();
	if (ptr) {
		((AnimClass *)ptr)->IsActive = true;
	}
	return(ptr);
}


/***********************************************************************************************
 * AnimClass::delete -- Returns an anim object back to the free pool.                          *
 *                                                                                             *
 *    This routine is used to return an anim object back to the pool of free anim objects.     *
 *    Anim objects so returned are available to be reallocated for the next animation.         *
 *                                                                                             *
 * INPUT:   ptr   -- Pointer to the anim object to return to the pool.                         *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void AnimClass::operator delete(void *ptr)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void AnimClass::operator delete(void *ptr)");
#endif
	if (ptr) {
		((AnimClass *)ptr)->IsActive = false;
	}
	Anims.Free((AnimClass *)ptr);
}


/***********************************************************************************************
 * AnimClass::AnimClass -- The constructor for animation objects.                              *
 *                                                                                             *
 *    This routine is used as the constructor of animation objects. It initializes and adds    *
 *    the animation object to the display and logic systems.                                   *
 *                                                                                             *
 * INPUT:   animnum  -- The animation number to start.                                         *
 *          coord    -- The location of the animation.                                         *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *   08/03/1994 JLB : Added a delayed affect parameter.                                        *
 *=============================================================================================*/
AnimClass::AnimClass(AnimType animnum, COORDINATE coord):
	Class(&AnimTypeClass::As_Reference(animnum))
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("AnimClass::AnimClass(AnimType animnum, COORDINATE coord, unsigned char timedelay, unsigned char loop, TARGET target, unsigned char colormain, unsigned char coloredge)");
#endif
	SetData(coord);
}


/***********************************************************************************************
 * AnimClass::AnimClass -- The constructor for animation objects.                              *
 *                                                                                             *
 *    This routine is used as the constructor of animation objects. It initializes and adds    *
 *    the animation object to the display and logic systems.                                   *
 *                                                                                             *
 * INPUT:   animnum  -- The animation number to start.                                         *
 *          coord    -- The location of the animation.                                         *
 *          timedelay-- The delay before the animation starts.                                 *
 *          loop     -- The number of times to loop this animation.                            *
 *          payback  -- The object blamed for any damage inflicted by this animation.          *
 *          owner    -- The house blamed for any damage, if no object is available.            *
 *          target   -- For laser animations, this gives the target for the beam.              *
 *          colormain-- For laser animations, this gives the main color for the beam.          *
 *          coloredge-- For laser animations, this gives the edge color for the beam.          *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *   08/03/1994 JLB : Added a delayed affect parameter.                                        *
 *=============================================================================================*/
AnimClass::AnimClass(AnimType animnum, COORDINATE coord, unsigned char timedelay, unsigned char loop, TechnoClass * payback, HousesType owner, TARGET target, unsigned char colormain, unsigned char coloredge):
	Class(&AnimTypeClass::As_Reference(animnum))
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("AnimClass::AnimClass(AnimType animnum, COORDINATE coord, unsigned char timedelay, unsigned char loop, TARGET target, unsigned char colormain, unsigned char coloredge)");
#endif
	SetData(coord, timedelay, loop, payback, owner, target, colormain, coloredge);
}


/***********************************************************************************************
 * AnimClass::AnimClass -- The constructor for animation objects.                              *
 *                                                                                             *
 *    This routine is used as the constructor of animation objects. It initializes and adds    *
 *    the animation object to the display and logic systems.                                   *
 *                                                                                             *
 * INPUT:   animnum  -- The animation number to start.                                         *
 *          coord    -- The location of the animation.                                         *
 *          payback  -- The object blamed for any damage inflicted by this animation.          *
 *          owner    -- The house blamed for any damage, if no object is available.            *
 *          target   -- For laser animations, this gives the target for the beam.              *
 *          colormain-- For laser animations, this gives the main color for the beam.          *
 *          coloredge-- For laser animations, this gives the edge color for the beam.          *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *   08/03/1994 JLB : Added a delayed affect parameter.                                        *
 *=============================================================================================*/
AnimClass::AnimClass(AnimType animnum, COORDINATE coord, TechnoClass * payback, HousesType owner, TARGET target, unsigned char colormain, unsigned char coloredge):
	Class(&AnimTypeClass::As_Reference(animnum))
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("AnimClass::AnimClass(AnimType animnum, COORDINATE coord, unsigned char timedelay, unsigned char loop, TARGET target, unsigned char colormain, unsigned char coloredge)");
#endif
	SetData(coord, 0, 1, payback, owner, target, colormain, coloredge);
}


/***********************************************************************************************
 * AnimClass::SetData -- The constructor for animation objects.                                *
 *                                                                                             *
 *    This routine is used as the constructor of animation objects. It initializes and adds    *
 *    the animation object to the display and logic systems.                                   *
 *                                                                                             *
 * INPUT:   animnum  -- The animation number to start.                                         *
 *          coord    -- The location of the animation.                                         *
 *          timedelay-- The delay before the animation starts.                                 *
 *          loop     -- The number of times to loop this animation.                            *
 *          payback  -- The object blamed for any damage inflicted by this animation.          *
 *          owner    -- The house blamed for any damage, if no object is available.            *
 *          target   -- For laser animations, this gives the target for the beam.              *
 *          colormain-- For laser animations, this gives the main color for the beam.          *
 *          coloredge-- For laser animations, this gives the edge color for the beam.          *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *   08/03/1994 JLB : Added a delayed affect parameter.                                        *
 *   12/23/2026 MM  : Migrated to helper
 *=============================================================================================*/
void AnimClass::SetData(COORDINATE coord, unsigned char timedelay, unsigned char loop, TechnoClass * payback, HousesType owner, TARGET target, unsigned char colormain, unsigned char coloredge)
{
	Object = 0;
	Set_Payback(payback, owner);

	// Nyerguds's C&C Patch Project v1.04: Draw the laser beam as animation.
	// This needs to be added here already for the IsScorcher effect to work.
	if (Class->IsLaser && target != TARGET_NONE) {
		LaserStart = coord;
		LaserEndTarget = target;
		LaserEnd = As_Coord(target);
		LaserColorMain = colormain;
		LaserColorEdge = coloredge;
		// This adapts the beam to house colour! Nifty, but kinda useless lol.
		if (payback && 0) {
			void const* tbl = payback->Techno_Type_Class()->Remap_Table(payback->House, false);
			if (tbl) {
				unsigned char const* tblByte = (unsigned char const*)tbl;
				LaserColorMain = tblByte[0xB0];
				LaserColorEdge = tblByte[0xB2];
			}
		}
	}

	if (Class->Stages == -1) {
		((int&)Class->Stages) = Get_Build_Frame_Count(Class->Get_Image_Data());
	}
	if (Class->LoopEnd == -1) {
		((int&)Class->LoopEnd) = Class->Stages;
	}
	if (Class->IsNormalized) {
		Set_Rate(Options.Normalize_Delay(Class->Delay));
	} else {
		Set_Rate(Class->Delay);
	}
	Set_Stage(0);

	Accum = 0;
	coord = Adjust_Coord(coord);
	Unlimbo(coord);

	/*
	**	Drop zone smoke always reveals the map around itself.
	*/
	if (*this == ANIM_LZ_SMOKE) {
		Map.Sight_From(Coord_Cell(coord), 4, false);
	}

	/*
	**	Determine the time before the first animation process. For time delayed
	**	animations, this is the value passed as a parameter.
	*/
	Delay = timedelay;

	// 0xFF is infinite looping. The loop arg can't affect it.
	if (Class->Loops == 0xFF) {
		Loops = Class->Loops;
	} else {
		Loops = (unsigned char)MIN(0xFF, (MAX(loop, 1) * MAX(Class->Loops, 1)));
		Loops = (unsigned char)MAX(Loops, 1);
	}
	IsToDelete = false;
	IsBrandNew = true;
#ifdef NYERPATCH_OBSOLETE
	// MM 20250701: Disabled; this is not used anywhere at all
	IsAlternate = alt;
#endif
	IsInvisible = false;

	/*
	**	If the animation starts immediately, then play the associated sound effect now.
	*/
	if (!Delay) {
		Start();
	}
}


/***********************************************************************************************
 * AnimClass::~AnimClass -- Destructor for anim objects.                                       *
 *                                                                                             *
 *    This destructor handles removing the animation object from the system. It might require  *
 *    informing any object this animation is attached to that it is no longer attached.        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/29/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
AnimClass::~AnimClass(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("AnimClass::~AnimClass(void)");
#endif
	Validate();
	if (GameActive) {

		/*
		**	If this anim is attached to another object then check to see if this
		**	is the last anim attached to it. If this is the case, then inform the
		**	object that it is no longer attached to an animation.
		*/
		if (Object) {
			ObjectClass * to = Object;

			Object = NULL;
			/*
			**	Scan for any other animations that are attached to the object that
			**	this animation is attached to. If there are no others, then inform the
			**	attached object of this fact.
			*/
			bool animsfound = Object_Has_Other_Anims(to, false);
			if (Class->Damage) {

				bool burnersFound = false;
				// If no anims at all were attached, there won't be any fire-dealing ones either.
				if (animsfound) {
					burnersFound = Object_Has_Other_Anims(to, true);
				}
				/*
				**	If no more damage-dealing animations are attached,
				**	tell the object that it is no longer being damaged.
				*/
				if (!burnersFound) {
					to->Fire_Out();
				}
			}
			if (!animsfound) {
				to->Mark(MARK_OVERLAP_UP);
				to->IsAnimAttached = false;
				to->Mark(MARK_OVERLAP_DOWN);
			}
			Object = to;
		}

		Limbo();
		Object = NULL;
		Owner = HOUSE_NONE;
		Payback = TARGET_NONE;
	}
}


/***********************************************************************************************
 * AnimClass::AI -- This is the low level anim processor.                                      *
 *                                                                                             *
 *    This routine is called once per frame per animation. It handles transition between       *
 *    animation frames and marks the map for redraw as necessary.                              *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Speed is of upmost importance.                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void AnimClass::AI(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void AnimClass::AI(void)");
#endif
	Validate();
	/*
	**	For ground level based animations (ones that can run slowly as well as
	**	occur behind other ground objects) always cause the cell to be redrawn.
	*/
	if (!Delay && Class->IsGroundLayer) {
		Map.Refresh_Cells(Coord_Cell(Center_Coord()), Overlap_List());
	}

	/*
	**	Special case check to make sure that building on top of a smoke marker
	**	causes the smoke marker to vanish.
	*/
	if (Class->Type == ANIM_LZ_SMOKE && Map[Coord_Cell(Center_Coord())].Cell_Building()) {
		IsToDelete = true;
	}

	/*
	**	Delete this animation and bail early if the animation is flagged to be deleted
	**	immediately.
	*/
	if (IsToDelete) {
		delete this;
		return;
	}

	/*
	**	If this is a brand new animation, then don't process it the first logic pass
	**	since it might end up skipping the first animation frame before it has had a
	**	chance to draw it.
	*/
	if (IsBrandNew) {
		IsBrandNew = false;
		return;
	}

	if (Delay) {
		Delay--;
		if (!Delay) {
			Start();
		}
	} else {

		/*
		**	This is necessary because there is no recording of animations on the map
		**	and thus the animation cannot be intelligently flagged for redraw. Most
		**	animations move fast enough that they would need to be redrawn every
		**	game frame anyway so this isn't TOO bad.
		*/
		Mark(Is_Laser() ? MARK_CHANGE_REDRAW : MARK_CHANGE);

		if (StageClass::Graphic_Logic()) {
			int stage = Fetch_Stage();

			/*
			**	If this animation is attached to another object and it is a
			**	damaging kind of animation, then do the damage to the other
			**	object.
			*/
			if (Object && Class->Damage) {
				if (Object->Strength <= 0) {
					// Somehow already dead. Clear this.
					delete this;
					return;
				}
				unsigned int accum = Accum;

				accum += Class->Damage;

				if (accum > 255) {

					/*
					**	Administer the damage. If the object was destroyed by this anim,
					**	then the attached damaging anim is also destroyed.
					*/
					int damage = accum >> 8;
					// Nyerguds's C&C Patch Project v1.04: Burn anim damage attribution.
					// Burn anims now properly assign damage to the object / house that caused it.
					if (Object->Take_Damage(damage, 0, WARHEAD_FIRE, As_Techno(Payback), Owner, true) == RESULT_DESTROYED) {
						//Object = 0;
						delete this;
						return;
					}
				}
				Accum = (unsigned char)(accum & 0x00FF);
			}

			/*
			**	During the biggest stage (covers the most ground), perform any ground altering
			**	action required. This masks craters and scorch marks, so that they appear
			**	naturally rather than "popping" into existance while in plain sight.
			*/
			if (Class->Start+stage == Class->Biggest) {
				Middle();
			}

			/*
			**	Check to see if the last frame has been displayed. If so, then the
			**	animation either ends or loops.
			*/
			if ((Loops <= 1 && stage >= Class->Stages) || (Loops > 1 && stage >= Class->LoopEnd-Class->Start)) {

				/*
				**	Determine if this animation should loop another time. If so, then start the loop
				**	but if not, then proceed into the animation termination handler.
				*/
				// Loops set to 255 are considered eternal.
				if (Loops && Class->Loops < 0xFF) Loops--;
				if (Loops) {
					Set_Stage(Class->LoopStart);
				} else {

					/*
					**	The animation should end now, but first check to see if
					**	it needs to chain into another animation. If so, then the
					**	animation isn't technically over. It metamorphoses into the
					**	new form.
					*/
					if (Class->ChainTo != ANIM_NONE) {
//						AnimTypeClass const * aptr = &AnimTypeClass::As_Reference(Class->ChainTo);

						((AnimTypeClass const *&)Class) = &AnimTypeClass::As_Reference(Class->ChainTo);

						if (Class->IsNormalized) {
							Set_Rate(Options.Normalize_Delay(Class->Delay));
						} else {
							Set_Rate(Class->Delay);
						}
						Set_Stage(Class->Start);
					} else {
						delete this;
					}
				}
			}
		}
	}
}


/***********************************************************************************************
 * AnimClass::Attach_To -- Attaches animation to object specified.                             *
 *                                                                                             *
 *    An animation can be "attached" to an object. In such cases, the animation is rendered    *
 *    as an offset from the center of the object it is attached to. This allows affects such   *
 *    as fire or smoke to be consistently placed on the vehicle it is associated with.         *
 *                                                                                             *
 * INPUT:   obj   -- Pointer to the object to attach the animation to.                         *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/19/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void AnimClass::Attach_To(ObjectClass * obj)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void AnimClass::Attach_To(ObjectClass * obj)");
#endif
	Validate();
	if (!obj) return;

	obj->Mark(MARK_OVERLAP_UP);
	obj->IsAnimAttached = true;
	obj->Mark(MARK_OVERLAP_DOWN);
	Map.Remove(this, In_Which_Layer());
	Object = obj;
	Map.Submit(this, In_Which_Layer());
	Coord = Coord_Sub(Coord, obj->Center_Coord());
}


/***********************************************************************************************
 * AnimClass::In_Which_Layer -- Determines what render layer the anim should be in.            *
 *                                                                                             *
 *    Use this routine to find out which display layer (ground or air) that the animation      *
 *    should be in. This information is used to place the animation into the correct display   *
 *    list.                                                                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the layer that the animation should exist in.                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/25/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
LayerType AnimClass::In_Which_Layer(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("LayerType AnimClass::In_Which_Layer(void) const");
#endif
	Validate();
	// Nyerguds's C&C Patch Project v1.04: laser as animation
	// Always make Lasers sort as air.
	if (Class->IsLaser) {
		return(LAYER_TOP);
	}
	if ((Object || Class->IsGroundLayer)) {
		return(LAYER_GROUND);
	}
	return(LAYER_AIR);
}


/***********************************************************************************************
 * AnimClass::Start -- Processes initial animation side effects.                               *
 *                                                                                             *
 *    This routine is called when the animation first starts. Sometimes there are side effects *
 *    associated with this animation that must occur immediately. Typically, this is the       *
 *    sound effect assigned to this animation. If this animation is supposed to attach itself  *
 *    to any object at its location, then do so at this time as well.                          *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/30/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void AnimClass::Start(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void AnimClass::Start(void)");
#endif
	Validate();
	CELL cell = Coord_Cell(Coord);

	Mark();

	/*
	**	Play the sound effect for this animation.
	*/
	Sound_Effect(Class->Sound, Coord);

	/*
	**	If the stage where collateral effects occur is the first stage of the animation, then
	**	perform this action now. Subsequent checks against this stage value starts with the
	**	second frame of the animation.
	*/
	if (!Class->Biggest) {
		Middle();
	}

	/*
	**	If this is the kind of animation that sticks to whatever object is in the same
	**	location, then attach the animation to the object. If the animation is already
	**	attached, then do nothing.
	*/
	if (!Object && Class->IsSticky && Map.In_Radar(cell)) {
		UnitClass * unit = Map[cell].Cell_Unit();

		if (unit && *unit == UNIT_GUNBOAT) {
			Attach_To(unit);
		}
	}
}


/***********************************************************************************************
 * AnimClass::Middle -- Processes any middle events.                                           *
 *                                                                                             *
 *    This routine is called when the animation as reached its largest stage. Typically, this  *
 *    routine is used to cause scorches or craters to appear at a cosmetically pleasing        *
 *    moment.                                                                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/30/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void AnimClass::Middle(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void AnimClass::Middle(void)");
#endif
	Validate();
	CELL cell = Coord_Cell(Center_Coord());
	CellClass * cellptr = &Map[cell];
	TechnoClass * blame = As_Techno(Payback);
	AnimClass * spreadfire;
	if (Class->Type == ANIM_ATOM_BLAST) {

		// Nyerguds's C&C Patch Project v1.04: Remove obsolete nuke payback scan.
		// Now fully handled by Payback + Owner.
#ifdef NYERPATCH_OBSOLETE
		/*
		**	Find someone to blame the explosion on. This is necessary in
		**	order to properly enact retribution and record the kill for
		**	score purposes.
		*/
		BuildingClass * building = NULL;
		TechnoClass * backup = NULL;
		if (Owner != HOUSE_NONE) {
			for (int index = 0; index < Logic.Count(); index++) {
				ObjectClass * obj = Logic[index];

				if (obj && obj->Is_Techno() && obj->Owner() == Owner) {
					backup = (TechnoClass *)obj;
					if (obj->What_Am_I() == RTTI_BUILDING && *((BuildingClass *)obj) == STRUCT_TEMPLE) {
						building = (BuildingClass *)obj;
						break;
					}
				}
			}

			if (!building) building = (BuildingClass *)backup;
		}
#endif

		int radius = 3;
		int rawdamage = 200;
		if (GameToPlay == GAME_NORMAL) {
			radius = 4;
			rawdamage = 1000;
			Fade_Palette_To(WhitePalette, 30, NULL);
		}
		for (int x = -radius; x <= radius; x++) {
			for (int y = -radius; y <= radius; y++) {
				int xpos = Cell_X(cell) + x;
				int ypos = Cell_Y(cell) + y;

				/*
				**	If the potential damage cell is outside of the map bounds,
				**	then don't process it. This unusual check method ensures that
				**	damage won't wrap from one side of the map to the other.
				*/
				if ((unsigned)xpos > MAP_CELL_W) {
					continue;
				}
				if ((unsigned)ypos > MAP_CELL_H) {
					continue;
				}
				CELL tcell = XY_Cell(xpos, ypos);
				if (!Map.In_Radar(tcell)) continue;

				// The intended algorithm was probably to reduce over distance,
				// but it uses the constant value "radius" instead of the distance
				// from the center, resulting in a constant damage value.
				int damage = rawdamage / ((ABS(radius)/2)+1);
				// The corrected algorithm would probably be this:
				//int dist = max(abs(x), abs(y));
				//int damage = rawdamage / ((dist/2)+1);
				// However, this would need carefully chosen damage values since
				// it could easily make the multiplayer nuke a CY killer.
				// For now, I'm not touching it. -Nyerguds
				Explosion_Damage(Cell_Coord(tcell), damage, blame, Owner, WARHEAD_FIRE);
				new SmudgeClass(Random_Pick(SMUDGE_SCORCH1, SMUDGE_SCORCH6), Cell_Coord(tcell));
			}
		}
		Shake_Screen(3);
		if (GameToPlay == GAME_NORMAL) {
			Fade_Palette_To(GamePalette, 15, NULL);
		}
	}

	/*
	**	If this animation leaves scorch marks (e.g., napalm), then do so at this time.
	*/
	if (Class->IsScorcher) {
		COORDINATE smloc = Class->IsLaser ? LaserEnd : Center_Coord();
		if (smloc != 0L) {
			new SmudgeClass(Random_Pick(SMUDGE_SCORCH1, SMUDGE_SCORCH6), smloc);
		}
	}

	/*
	**	Some animations leave a crater when they occur. Artillery is a good example.
	**	Craters always remove the Tiberium where they occur.
	*/
	if (Class->IsCraterForming) {

		/*
		**	Craters reduce the level of Tiberium in the cell.
		*/
		cellptr->Reduce_Tiberium(6);

		/*
		**	If there already is a crater in the cell, then just expand the
		**	crater.
		*/
		new SmudgeClass(SMUDGE_CRATER1, Center_Coord());
	}

	/*
	**	Flame throwers leave scorch marks in unusual positions. In addition, they leave fire
	**	shards in unusual positions as well.
	*/
	if (Class->IsFlameThrower) {
		COORDINATE	c2 = Coord_Move(Center_Coord(), (DirType)((Class->Type - ANIM_FLAME_N)<<5), 0x00E0);
		CELL	cell = Coord_Cell(c2);
		COORDINATE	c3 = Map.Closest_Free_Spot(Coord_Move(Center_Coord(), (DirType)((Class->Type - ANIM_FLAME_N)<<5), 0x0140), true);

		c2 = Map.Closest_Free_Spot(c2, true);
		if (c3 && (Random_Pick(0, 1) == 1)) {
			if (!Map[Coord_Cell(c3)].Cell_Terrain()) {
				new AnimClass(ANIM_FIRE_SMALL, c3, 0, 2);
			}
		}
		if (c2 && (Random_Pick(0, 1) == 1)) {
			if (!Map[Coord_Cell(c2)].Cell_Terrain()) {
				new AnimClass(ANIM_FIRE_SMALL, c2, 0, 2);
			}
		}
		new SmudgeClass(SMUDGE_SCORCH1, c2);
		if (c3 && (Random_Pick(0, 1) == 1)) {
			if (!Map[Coord_Cell(c3)].Cell_Terrain()) {
				new AnimClass(ANIM_SMOKE_M, c3);
			}
		}
	}

	AnimClass * newanim;

	/*
	**	If this animation spawns side effects during its lifetime, then
	**	do so now.
	*/
	switch (Class->Type) {
		case ANIM_ION_CANNON: {
				// Nyerguds's C&C Patch Project v1.04: Remove obsolete ion payback scan.
				// Now fully handled by Payback + Owner.
#ifdef NYERPATCH_OBSOLETE
				BuildingClass * building = NULL;
				TechnoClass * backup = NULL;
				if (Owner != HOUSE_NONE) {
					for (int index = 0; index < Logic.Count(); index++) {
						ObjectClass * obj = Logic[index];

						if (obj && obj->Is_Techno() && obj->Owner() == Owner && !obj->IsInLimbo) {
							backup = (TechnoClass *)obj;
							if (obj->What_Am_I() == RTTI_BUILDING && *((BuildingClass *)obj) == STRUCT_EYE) {
								building = (BuildingClass *)obj;
								break;
							}
						}
					}

					if (!building) building = (BuildingClass *)backup;
				}
#endif
				Explosion_Damage(Center_Coord(), 600, blame, Owner, WARHEAD_PB);
			}
			break;

		case ANIM_NAPALM1:
		case ANIM_NAPALM2:
		case ANIM_NAPALM3:
			new AnimClass(ANIM_FIRE_SMALL, Map.Closest_Free_Spot(Coord_Scatter(Center_Coord(), 0x0040), true), 0, ((Random_Pick(0, 1) == 1) ? 1 : 2));
			if (Random_Pick(0, 1) == 1) {
				new AnimClass(ANIM_FIRE_SMALL, Map.Closest_Free_Spot(Coord_Scatter(Center_Coord(), 0x00A0), true), 0, ((Random_Pick(0, 1) == 1) ? 1 : 2));
			}
			if (Random_Pick(0, 1) == 1) {
				new AnimClass(ANIM_FIRE_MED, Map.Closest_Free_Spot(Coord_Scatter(Center_Coord(), 0x0070), true), 0, ((Random_Pick(0, 1) == 1) ? 1 : 2));
			}
			break;

		case ANIM_FIRE_MED:
		case ANIM_FIRE_MED2:
			// Nyerguds's C&C Patch Project v1.04: Retain damage culprit on attached anims.
			// When extra anim is attached to Object, copy damage attribution.
			newanim = new AnimClass(ANIM_FIRE_SMALL, Center_Coord(), 0, ((Random_Pick(0, 1) == 1) ? 1 : 2), As_Techno(Payback), Owner);
			if (newanim && Object) {
				newanim->Attach_To(Object);
			}
			break;

		default:
			break;
	}
}


/***********************************************************************************************
 * AnimClass::Set_Payback -- Sets the object to retaliate to                                   *
 *                                                                                             *
 *    This routine sets the object to retaliate to, and, if no object is available,            *
 *    then at least the house to blame.                                                        *
 *    Set_Payback - Created for Nyerguds's C&C Patch Project v1.04.                            *
 *                                                                                             *
 * INPUT:   payback    -- Techno object to pay back for the damage caused.                     *
 *                                                                                             *
 *          house      -- Fallback house in case no techno is available to blame.              *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Always set this from the constructor; if the animation is short it might        *
 *             need this information immediately.                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/26/2025 MM  : Created.                                                                 *
 *=============================================================================================*/
void AnimClass::Set_Payback(TechnoClass * payback, HousesType house)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void AnimClass::Set_Payback(TechnoClass * payback, HousesType house)");
#endif
	TARGET source = TARGET_NONE;
	HousesType owner = HOUSE_NONE;
	if (payback) {
		source = payback->As_Target();
		if (payback->House) {
			owner = payback->Owner();
		}
	}
	Payback = source;
	if (owner == HOUSE_NONE) {
		owner = house;
	}
	Owner = owner;
}


/***********************************************************************************************
 * AnimClass::As_Target -- Converts the animation into a target value.                         *
 *                                                                                             *
 *    This support routine is used to convert the animation (as a pointer) into a target       *
 *    value (which is a number).                                                               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the animation as a target value.                                           *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/08/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
TARGET AnimClass::As_Target(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("TARGET AnimClass::As_Target(void) const");
#endif
	Validate();
	return(Build_Target(KIND_ANIMATION, Anims.ID(this)));
}


/***************************************************************************
 * AnimClass::Adjust_Coord -- Adjusts anim coordinates                     *
 *                                                                         *
 * INPUT:      none                                                        *
 *                                                                         *
 * OUTPUT:     none                                                        *
 *                                                                         *
 * HISTORY:                                                                *
 *   05/17/1995 PWG : Created.                                             *
 *=========================================================================*/
COORDINATE AnimClass::Adjust_Coord(COORDINATE coord)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("COORDINATE AnimClass::Adjust_Coord(COORDINATE coord)");
#endif
	Validate();
	int x,y;

 	switch (Class->Type) {
		case ANIM_ATOM_DOOR:
			x = -1;
			y = -36;
			break;

		default:
			return(coord);
	}
	COORDINATE addval = XYPixel_Coord(x, y);
	coord = Coord_Add(coord, addval);
	return(coord);
}


/***********************************************************************************************
 * AnimClass::Detach -- Remove animation if attached to target.                                *
 *                                                                                             *
 *    This routine is called when the specified target is being removed from the game. If this *
 *    animation happens to be attached to this object, then the animation must be remove as    *
 *    well.                                                                                    *
 *                                                                                             *
 * INPUT:   target   -- The target that is about to be destroyed.                              *
 *                                                                                             *
 *          all      -- Is the target being destroyed RIGHT NOW? If not, then it will be       *
 *                      destroyed soon. In that case, the animation should continue to remain  *
 *                      attached for cosmetic reasons.                                         *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/30/1995 JLB : Created.                                                                 *
 *   07/02/1995 JLB : Detach is a precursor to animation destruction.                          *
 *=============================================================================================*/
void AnimClass::Detach(TARGET target, bool all)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void AnimClass::Detach(TARGET target, bool all)");
#endif
	Validate();

	if (target == Payback) {
		Payback = NULL;
	}

	// If the laser is tracking an object, stop doing ihat.
	// Laser tracking should constantly update LaserEnd anyway.
	// The remainder of the beam will keep firing at the point where the target died.
	if (target == LaserEndTarget) {
		LaserEndTarget = NULL;
	}

	if (Object && Object->As_Target() == target && all) {

		// Nyerguds's C&C Patch Project v1.04: Fix Fire_Out logic.
		// Check for other damage-dealing anims here and call Fire_Out() if none are left.
		if (!Object_Has_Other_Anims(Object, true)) {
			Object->Fire_Out();
		}

		Map.Remove(this, In_Which_Layer());
		Object = NULL;
		IsToDelete = true;
	}
}


/***********************************************************************************************
 * AnimClass::Get_Laser_Overlap -- Generates the overlap list for a laser beam.                *
 *                                                                                             *
 *    Use this routine to generate the overlap list for a laser beam. This will generate a     *
 *    list every time it is called, from the currently cached LaserStart and LaserEnd coords.  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns a pointer to the overlap list for this particular instance of the          *
 *          animation.                                                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
short const * AnimClass::Get_Laser_Overlap() const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("short const * AnimClass::Get_Laser_Overlap() const");
#endif
	static short OverlapLaser[LASER_OVERLAP_MAX + 1];
	static short GuideOverlapLaser[LASER_OVERLAP_LINE_MAX + 1];

	const int bufflen = sizeof(OverlapLaser) / sizeof(short);
	const int guide_len = sizeof(GuideOverlapLaser) / sizeof(short);
	// Build LASER overlap list.
	COORDINATE origin = LaserStart;
	COORDINATE dest = LaserEnd;
	if (!Is_Laser() || origin == 0L || dest == 0L) {
		OverlapLaser[0] = REFRESH_EOL;
		return(&OverlapLaser[0]);
	}
	// This whole grid needs to be made relative to the real animation origin point, not the truncated one.
	int orig_x = Coord_Pixel_X(origin);
	int orig_y = Coord_Pixel_Y(origin);
	if (!Map.Push_Onto_TacMap(origin, dest)) {
		OverlapLaser[0] = REFRESH_EOL;
		return(&OverlapLaser[0]);
	}
	for (int i = 0; i < bufflen; ++i) {
		OverlapLaser[i] = 0;
	}
	int count = 0;
	int guide_count = 0;
	// This function adds a 3x3 of cells to refresh around each main found cell, so don't worry about the edge lines.
	// The "guide" buffer is only filled with the straight line, while the full buffer gets the 3x3 around it.
	Build_Line_Overlap_List(Coord_Pixel_X(origin), Coord_Pixel_Y(origin), Coord_Pixel_X(dest), Coord_Pixel_Y(dest), orig_x, orig_y,
	 	CELL_PIXEL_W, CELL_PIXEL_H, 1, OverlapLaser, bufflen, count, GuideOverlapLaser, guide_len, guide_count);
	return(&OverlapLaser[0]);
}


/***********************************************************************************************
 * AnimClass::Get_Laser_Coords -- Gets all coordinates for drawing a laser line.               *
 *                                                                                             *
 *    This routine converts the origin and destination coordinates of a laser beam to the      *
 *    start and end coordinates of all three lines to draw, possibly truncated to adjust       *
 *    for points that fall outside the currently viewed area.                                  *
 *    Added for Nyerguds's C&C Patch Project v1.04: Draw the laser beam as animation.          *
 *                                                                                             *
 * INPUT:   main       -- The origin of the laser beam. Gets adapted to true start point.      *
 *          dest       -- The end point of the laser beam. Gets adapted to true end point.     *
 *          side1      -- Output coordinates for the start of the first side beam.             *
 *          dest1      -- Output coordinates for the end of the first side beam.               *
 *          side2      -- Output coordinates for the start of the second side beam.            *
 *          dest2      -- Output coordinates for the end of the second side beam.              *
 *          limittotac -- Truncate points to all fall inside the TacMap.                       *
 *          forrefresh -- Spread out both start and end points, and make the spread larger.    *
 *                                                                                             *
 * OUTPUT:  False if all lines are outside the Tac screen and nothing should be drawn.         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/20/2026 MM  : Split off from laser drawing function to be reusable for overlap list.   *
 *=============================================================================================*/
bool AnimClass::Get_Laser_Coords(COORDINATE& main, COORDINATE& dest, COORDINATE& side1, COORDINATE& dest1, COORDINATE& side2, COORDINATE& dest2, bool limittotac)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool AnimClass::Get_Laser_Coords(COORDINATE& main, COORDINATE& dest, COORDINATE& side1, COORDINATE& dest1, COORDINATE& side2, COORDINATE& dest2, bool limittotac) const");
#endif
	// Nudged pixels for all facings               N   NE  E   SE  S   SW  W   NW
	static const char _nudge_x1a[FACING_COUNT] = { -1, -1,  0,  0,  1,  1,  0,  0};
	static const char _nudge_y1a[FACING_COUNT] = {  0,  0, -1, -1,  0,  0,  1,  1};
	static const char _nudge_x1b[FACING_COUNT] = {  1,  0,  0, -1, -1,  0,  0,  1};
	static const char _nudge_y1b[FACING_COUNT] = {  0,  1,  1,  0,  0, -1, -1,  0};
	// Translate to map pixels, for calculations
	int x1 = Lepton_To_Pixel(Coord_X(main));
	int y1 = Lepton_To_Pixel(Coord_Y(main));
	int x2 = Lepton_To_Pixel(Coord_X(dest));
	int y2 = Lepton_To_Pixel(Coord_Y(dest));
	// Spread out the beam according to the direction of the target so it always looks nice.
	FacingType facing = Facing_To_8((DirType)Desired_Facing8(x1, y1, x2, y2));
	//bool factor = forrefresh ? CELL_PIXEL_W / 2: 1;
	int x1a = x1 + _nudge_x1a[facing]; // * factor;
	int y1a = y1 + _nudge_y1a[facing]; // * factor;
	int x1b = x1 + _nudge_x1b[facing]; // * factor;
	int y1b = y1 + _nudge_y1b[facing]; // * factor;

	// Convert back to coords so we can execute Push_Onto_TacMap
	side1 = XYP_Coord(x1a, y1a);
	dest1 = dest;
	side2 = XYP_Coord(x1b, y1b);
	dest2 = dest;
	//if (forrefresh) {
	//	facing = Facing_To_8((DirType)Desired_Facing8(x2, y2, x1, y1));
	//	int x2a = x2 + _nudge_x1b[facing] * factor;
	//	int y2a = y2 + _nudge_y1b[facing] * factor;
	//	int x2b = x2 + _nudge_x1a[facing] * factor;
	//	int y2b = y2 + _nudge_y1a[facing] * factor;
	//	dest1 = XYP_Coord(x2a, y2a);
	//	dest2 = XYP_Coord(x2b, y2b);
	//}
	if (limittotac) {
		// Limit to TacMap
		bool mainok = Map.Push_Onto_TacMap(main, dest);
		bool side1ok = Map.Push_Onto_TacMap(side1, dest1);
		bool side2ok = Map.Push_Onto_TacMap(side2, dest2);
		if (!mainok && !side1ok && !side2ok) {
			main = dest = side1 = dest1 = side2 = dest2 = 0L;
			return(false);
		}
		if (!mainok) {
			main = dest = 0L;
		}
		if (!side1ok) {
			side1 = dest1 = 0L;
		}
		if (!side2ok) {
			side2 = dest2 = 0L;
		}
	}
	return(true);
}


/***********************************************************************************************
 * AnimClass::Get_Laser_Lines -- converts coordinates to on-screen laser line pixel offsets.   *
 *                                                                                             *
 *    This routine converts the origin and destination coordinates of a laser beam to the      *
 *    pixel-based offsets of all three lines to draw. The lines all have the same end point.   *
 *    The returned line coordinates are pixel positions relative to the Tac screen, ready      *
 *    to be drawn on the screen.                                                               *
 *    Added for Nyerguds's C&C Patch Project v1.04: Draw the laser beam as animation.          *
 *                                                                                             *
 * INPUT:   source    -- The origin of the laser beam.                                         *
 *          dest      -- The end point of the laser beam.                                      *
 *          mainl     -- The line drawing info for the central beam.                           *
 *          sidel1    -- The line drawing info for the first side beam.                        *
 *          sidel2    -- The line drawing info for the second side beam.                       *
 *                                                                                             *
 * OUTPUT:  False if all lines are outside the Tac screen and nothing should be drawn.         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/20/2026 MM  : Split off from laser drawing function to be reusable for overlap list.   *
 *=============================================================================================*/
bool AnimClass::Get_Laser_Lines(COORDINATE source, COORDINATE dest, DrawLineStruct& mainl, DrawLineStruct& sidel1, DrawLineStruct& sidel2)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool AnimClass::Get_Laser_Lines(COORDINATE source, COORDINATE dest, DrawLineStruct& mainl, DrawLineStruct& sidel1, DrawLineStruct& sidel2) const");
#endif
	int x1,y1, x2,y2, x1a,y1a, x2a,y2a, x1b,y1b, x2b,y2b;
	COORDINATE main = source;
	COORDINATE destm = dest;
	COORDINATE side1, dest1, side2, dest2;
	bool ok = Get_Laser_Coords(main, destm, side1, dest1, side2, dest2, true);
	if (!ok) {
		// Empty constructor sets "draw" to false.
		mainl = DrawLineStruct();
		sidel1 = DrawLineStruct();
		sidel2 = DrawLineStruct();
		return(false);
	}
	if (main == 0L && destm == 0L) {
		mainl = DrawLineStruct();
	} else {
		Map.Coord_To_Pixel(main, x1, y1);
		Map.Coord_To_Pixel(destm, x2, y2);
		mainl = DrawLineStruct(x1, y1, x2, y2, true);
	}
	if (side1 == 0L && dest1 == 0L) {
		sidel1 = DrawLineStruct();
	} else {
		Map.Coord_To_Pixel(side1, x1a, y1a);
		Map.Coord_To_Pixel(dest1, x2a, y2a);
		sidel1 = DrawLineStruct(x1a, y1a, x2a, y2a, true);
	}
	if (side2 == 0L && dest2 == 0L) {
		sidel2 = DrawLineStruct();
	} else {
		Map.Coord_To_Pixel(side2, x1b, y1b);
		Map.Coord_To_Pixel(dest2, x2b, y2b);
		sidel2 = DrawLineStruct(x1b, y1b, x2b, y2b, true);
	}
	return(true);
}


/***********************************************************************************************
 * AnimClass::Draw_Laser -- draws the laser beam                                               *
 *                                                                                             *
 *    This routine is called for calling the special laser beam effect when a laser            *
 *    weapon is fired.                                                                         *
 *    Aded for Nyerguds's C&C Patch Project v1.04: Draw the laser beam as animation.           *
 *                                                                                             *
 * INPUT:   source    -- The origin of the laser beam.                                         *
 *          dest      -- The target to fire upon.                                              *
 *          centercol -- The color to use for the center of the laser beam.                    *
 *          edgecol   -- The color to use for the edge of the laser beam.                      *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/01/2025 MM  : Migrated from BuildingClass::Fire_At, added directional offsets          *
 *   12/20/2026 MM  : Migrated from TechnoClass to AnimClass.                                  *
 *=============================================================================================*/
void AnimClass::Draw_Laser(COORDINATE source, COORDINATE dest, unsigned char colmain, unsigned char coledge, WindowNumberType window)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void AnimClass::Draw_Laser(COORDINATE source, COORDINATE dest, unsigned char colmain, unsigned char coledge, WindowNumberType window)");
#endif

	DrawLineStruct mainl, sidel1, sidel2;

	// Spread out the beam according to the direction of the target so it always looks nice.
	// Then trims the result to the map border.
	if (!Get_Laser_Lines(source, dest, mainl, sidel1, sidel2))	{
		return;
	}
	GraphicViewPortClass draw_window(LogicPage->Get_Graphic_Buffer(),
												WindowList[window][WINDOWX] << 3 + LogicPage->Get_XPos(),
												WindowList[window][WINDOWY] + LogicPage->Get_YPos(),
												WindowList[window][WINDOWWIDTH] << 3,
												WindowList[window][WINDOWHEIGHT]);
	if (draw_window.Lock()) {
		if (sidel1.draw) {
			 draw_window.Draw_Line(sidel1.orig_x, sidel1.orig_y, sidel1.dest_x, sidel1.dest_y, coledge); // 0x7D
		}
		if (sidel2.draw) {
			 draw_window.Draw_Line(sidel2.orig_x, sidel2.orig_y, sidel2.dest_x, sidel2.dest_y, coledge); // 0x7D
		}
		if (mainl.draw) {
			 draw_window.Draw_Line(mainl.orig_x, mainl.orig_y, mainl.dest_x, mainl.dest_y, colmain); // 0x7D
		}
	}
	draw_window.Unlock();
}


/***********************************************************************************************
 * AnimClass::Object_Has_Other_Anims -- Check if the object has other animations attached.     *
 *                                                                                             *
 *    This routine can be used to check if the object that is attached to this animation       *
 *    has more animations attached to it. It can specifically check only on damage-dealing     *
 *    animations, since those determine when the object is no longer considered "on fire".     *
 *    The current animation will always be ignored when encountered in the list.               *
 *    Object_Has_Other_Anims - Created for Nyerguds's C&C Patch Project v1.04.                 *
 *                                                                                             *
 * INPUT:   object   -- The object that this animation is attached to.                         *
 *                                                                                             *
 *          damaging -- True if this should only check for damage-dealing (burn) animations.   *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/26/2025 MM  : Created.                                                                 *
 *=============================================================================================*/
bool AnimClass::Object_Has_Other_Anims(ObjectClass * object, bool damaging)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool AnimClass::Object_Has_Other_Anims(ObjectClass * object, bool damaging)");
#endif
	if (!object) {
		return(false);
	}
	bool otherFound = false;
	for (int index = 0; index < Anims.Count(); index++) {
		AnimClass * anim = Anims.Ptr(index);
		if (anim == this) continue;
		if (anim->Object == object && (!damaging || anim->Class->Damage)) {
			otherFound = true;
			break;
		}
	}
	return(otherFound);
}
