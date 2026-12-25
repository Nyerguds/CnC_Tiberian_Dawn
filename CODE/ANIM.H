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

/* $Header:   F:\projects\c&c\vcs\code\anim.h_v   2.20   16 Oct 1995 16:45:40   JOE_BOSTIC  $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : ANIM.H                                                       *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : May 30, 1994                                                 *
 *                                                                                             *
 *                  Last Update : May 30, 1994   [JLB]                                         *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#ifndef ANIM_H
#define ANIM_H

#include	"type.h"

/**********************************************************************************************
**	This is the class that controls the shape animation objects. Shape animation objects are
**	displayed over the top of the game map. Typically, they are used for explosion and fire
**	effects.
*/
class AnimClass : public ObjectClass, private StageClass {
	public:

		static void * AnimClass::operator new(size_t size);
		static void AnimClass::operator delete(void *ptr);
		AnimClass(void) : Class(0) {Owner=HOUSE_NONE;Object=0;};		// Default constructor does nothing.
		AnimClass(AnimType animnum, COORDINATE coord);
		AnimClass(AnimType animnum, COORDINATE coord, unsigned char timedelay, unsigned char loop=1, TechnoClass * payback = TARGET_NONE, HousesType owner = HOUSE_NONE, TARGET target = TARGET_NONE, unsigned char colormain = 0x0F, unsigned char coloredge = 0x0F);
		AnimClass(AnimType animnum, COORDINATE coord, TechnoClass * payback, HousesType owner = HOUSE_NONE, TARGET target = TARGET_NONE, unsigned char colormain = 0x0F, unsigned char coloredge = 0x0F);
		virtual ~AnimClass(void);
		operator AnimType(void) const {return Class->Type;};
		virtual RTTIType What_Am_I(void) const {return RTTI_ANIM;};

		/*---------------------------------------------------------------------
		**	Member function prototypes.
		*/
		static void Init(void);

		void  Attach_To(ObjectClass *obj);
		void  Make_Invisible(void) {IsInvisible = true;};

		virtual bool Can_Place_Here(COORDINATE ) const {return true;}
		virtual bool Mark(MarkType mark=MARK_CHANGE);
		virtual bool Render(bool forced);
		virtual COORDINATE Center_Coord(void) const;
		virtual COORDINATE Sort_Y(void) const;
		virtual LayerType In_Which_Layer(void) const;
		virtual ObjectTypeClass const & Class_Of(void) const {return *Class;};
		virtual short const * Occupy_List(void) const;
		virtual short const * Overlap_List(bool /*redraw*/ = false) const;
		virtual void Draw_It(int x, int y, WindowNumberType window);
		virtual void AI(void);
		virtual TARGET As_Target(void) const;
		virtual void Detach(TARGET target, bool all);
		virtual bool Is_Laser(void) const { return Class->IsLaser; }
		static bool Get_Laser_Coords(COORDINATE& source, COORDINATE& dest, COORDINATE& side1, COORDINATE& dest1, COORDINATE& side2, COORDINATE& dest2, bool limittotac);
		static bool Get_Laser_Lines(COORDINATE source, COORDINATE dest, DrawLineStruct& mainl, DrawLineStruct& sidel1, DrawLineStruct& sidel2);
		/*
		**	File I/O.
		*/
		bool Load(FileClass & file);
		bool Save(FileClass & file);
		virtual void Code_Pointers(void);
		virtual void Decode_Pointers(void);

		/*
		**	Dee-buggin' support.
		*/
		int Validate(void) const;

		/*
		**	If this animation is attached to an object, then this points to that object. An
		**	animation that is attached will follow that object as it moves. This is important
		**	for animations such as flames and smoke.
		*/
		ObjectClass * Object;

		/*
		**	If this animation has an owner, then it will be recorded here. An owner
		**	is used when damage is caused by this animation during the middle of its
		**	animation.
		*/
		HousesType Owner;
		
		/*
		**	If this animation deals damage, records who sent this "present" so that
		**	an appropriate "thank you" can be returned.
		*/
		TARGET Payback;

		/*
		**	This counter tells how many more times the animation should loop before it
		**	terminates.
		*/
		unsigned char Loops;

		/*
		**	Added by Nyerguds's C&C Patch Project v1.04: Draw the laser beam as animation.
		**	Laser target. This is tracked as long as the animation and the target live.
		**	If the target gets removed, the last end location will remain cached in LaserEnd.
		*/
		TARGET LaserEndTarget;

		/*
		**	Added by Nyerguds's C&C Patch Project v1.04: Draw the laser beam as animation.
		**	Laser line coordinates, if the type is a Laser. These are cached from the
		**	original animation coords and the target coords each time a beam is drawn, so
		**	the refresh can generate a correct cells list to clean it up.
		*/
		COORDINATE LaserStart;
		COORDINATE LaserEnd;

		/*
		**	Added by Nyerguds's C&C Patch Project v1.04: Draw the laser beam as animation.
		**	Laser colors. These indicate the brighter center and darker edge of the laser
		**	beam, as palette indices.
		*/
		unsigned char LaserColorMain, LaserColorEdge;

	protected:
		void SetData(COORDINATE coord, unsigned char timedelay=0, unsigned char loop=1, TechnoClass * payback = TARGET_NONE, HousesType owner = HOUSE_NONE, TARGET target = TARGET_NONE, unsigned char colormain = 0x0F, unsigned char coloredge = 0x0F);
		void Middle(void);
		void Start(void);
		bool Object_Has_Other_Anims(ObjectClass * object, bool damaging);
		void Set_Payback(TechnoClass * payback, HousesType house = HOUSE_NONE);
		void Draw_Laser(COORDINATE source, COORDINATE dest, unsigned char centercol, unsigned char edgecol, WindowNumberType window);
		short const * AnimClass::Get_Laser_Overlap() const;

	private:
		/*
		** Define a function to make adjustments for where special animations
		** are going to render.
		*/
		COORDINATE Adjust_Coord(COORDINATE coord);

		/*
		**	Delete this animation at the next opportunity. This is flagged when the
		**	animation is to be prematurely ended as a result of some outside event.
		*/
		unsigned IsToDelete:1;

		/*
		**	If the animation has just been created, then don't do any animation
		**	processing until it has been through the render loop at least once.
		*/
		unsigned IsBrandNew:1;

#ifdef NYERPATCH_OBSOLETE
		// MM 20250701: Disabled; this is not used anywhere at all
		// Use alternate color when drawing?
		unsigned IsAlternate:1;
#endif

		/*
		**	If this animation is invisible, then this flag will be true. An invisible
		**	animation is one that is created for the sole purpose of keeping all
		**	machines syncronised. It will not be displayed.
		*/
		unsigned IsInvisible:1;

		/*
		**	This points to the type of animation object this is.
		*/
		AnimTypeClass const * const Class;

		/*
		**	Is this animation in a temporary suspended state?  If so, then it won't
		**	be rendered until this flag is false. The flag will be set to false
		**	after the first countdown timer reaches 0.
		*/
		unsigned char Delay;

		/*
		**	If this is an animation that damages whatever it is attached to, then this
		**	value holds the accumulation of fractional damage points. When the accumulated
		**	fractions reach 256, then one damage point is applied to the attached object.
		*/
		unsigned char Accum;

		/*
		** This contains the value of the Virtual Function Table Pointer
		*/
		static void * VTable;
};



#endif
