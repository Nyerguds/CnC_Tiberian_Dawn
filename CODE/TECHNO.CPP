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

/* $Header:   F:\projects\c&c\vcs\code\techno.cpv   2.13   02 Aug 1995 17:01:08   JOE_BOSTIC  $ */
/***********************************************************************************************
 ***             C O N F I D E N T I A L  ---  W E S T W O O D   S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : BASE.CPP                                                     *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : May 8, 1994                                                  *
 *                                                                                             *
 *                  Last Update : August 23, 1995 [JLB]                                        *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   TechnoClass::AI -- Handles AI processing for techno object.                               *
 *   TechnoClass::Assign_Destination -- Assigns movement destination to the object.            *
 *   TechnoClass::Assign_Target -- Assigns the targeting computer with specified target.       *
 *   TechnoClass::Base_Is_Attacked -- Handle panic response to base being attacked.            *
 *   TechnoClass::Can_Fire -- Determines if this techno object can fire.                       *
 *   TechnoClass::Can_Player_Fire -- Determines if the player can give this object a fire order*
 *   TechnoClass::Can_Player_Move -- Determines if the object can move be moved by player.     *
 *   TechnoClass::Can_Repair -- Determines if the object can and should be repaired.           *
 *   TechnoClass::Captured -- Handles capturing this object.                                   *
 *   TechnoClass::Clicked_As_Target -- Sets the flash count for this techno object.            *
 *   TechnoClass::Crew_Type -- Fetches the kind of crew this object contains.                  *
 *   TechnoClass::Debug_Dump -- Displays the base class data to the monochrome screen.         *
 *   TechnoClass::Desired_Load_Dir -- Fetches loading parameters for this object.              *
 *   TechnoClass::Detach -- Handles removal of target from tracking system.                    *
 *   TechnoClass::Do_Cloak -- Start the object into cloaking stage.                            *
 *   TechnoClass::Do_Shimmer -- Causes this object to shimmer if it is cloaked.                *
 *   TechnoClass::Do_Uncloak -- Cause the stealth tank to uncloak.                             *
 *   TechnoClass::Draw_It -- Draws the health bar (if necessary).                              *
 *   TechnoClass::Draw_Pips -- Draws the transport pips and other techno graphics.             *
 *   TechnoClass::Enter_Idle_Mode -- Object enters its default idle condition.                 *
 *   TechnoClass::Evaluate_Cell -- Determine the value and object of specified cell.           *
 *   TechnoClass::Evaluate_Object -- Determines score value of specified object.               *
 *   TechnoClass::Exit_Object -- Causes specified object to leave this object.                 *
 *   TechnoClass::Find_Docking_Bay -- Searches for a close docking bay.                        *
 *   TechnoClass::Find_Exit_Cell -- Finds an appropriate exit cell for this object.            *
 *   TechnoClass::Fire_At -- Fires projectile at target specified.                             *
 *   TechnoClass::Fire_Direction -- Fetches the direction projectile fire will take.           *
 *   TechnoClass::Get_Ownable -- Fetches the ownable bits for this object.                     *
 *   TechnoClass::Greatest_Threat -- Determines best target given search criteria.             *
 *   TechnoClass::Hidden -- Returns the object back into the hidden state.                     *
 *   TechnoClass::In_Range -- Determines if specified target is within weapon range.           *
 *   TechnoClass::In_Range -- Determines if specified target is within weapon range.           *
 *   TechnoClass::In_Range -- Determines if the specified coordinate is within range.          *
 *   TechnoClass::Is_Techno -- Confirms that this is a TechnoClass object.                     *
 *   TechnoClass::Is_Weapon_Equipped -- Determines if this object has a combat weapon.         *
 *   TechnoClass::Kill_Cargo -- Destroys any cargo attached to this object.                    *
 *   TechnoClass::Mark -- Handles marking of techno objects.                                   *
 *   TechnoClass::Nearby_Location -- Radiates outward looking for clear cell nearby.           *
 *   TechnoClass::Owner -- Who is the owner of this object?                                    *
 *   TechnoClass::Per_Cell_Process -- Handles once-per-cell operations for techno type objects.*
 *   TechnoClass::Pip_Count -- Fetches the number of pips to display on this object.           *
 *   TechnoClass::Player_Assign_Mission -- Assigns a mission as result of player input.        *
 *   TechnoClass::Random_Animate -- Performs some idle animation for the object.               *
 *   TechnoClass::Rearm_Delay -- Calculates the delay before firing can occur.                 *
 *   TechnoClass::Receive_Message -- Handles inbound message as appropriate.                   *
 *   TechnoClass::Record_The_Kill -- Records the death of this object.                         *
 *   TechnoClass::Remap_Table -- Fetches the appropriate remap table to use.                   *
 *   TechnoClass::Response_Attack -- Handles the voice response when given attack order.       *
 *   TechnoClass::Response_Sabotage -- Handles the voice response when given sabotage order.   *
 *   TechnoClass::Response_Move -- Handles the voice repsonse to a movement request.           *
 *   TechnoClass::Response_Select -- Handles the voice response when selected.                 *
 *   TechnoClass::Revealed -- Handles revealing an object to the house specified.              *
 *   TechnoClass::Risk -- Fetches the risk associated with this object.                        *
 *   TechnoClass::Scatter -- Causes the object to scatter to an adjacent cell.                 *
 *   TechnoClass::Select -- Selects object and checks to see if can be selected.               *
 *   TechnoClass::Set_Mission -- Forced mission set (used by editor).                          *
 *   TechnoClass::Stun -- Prepares the object for removal from the game.                       *
 *   TechnoClass::Take_Damage -- Records damage assessed to this object.                       *
 *   TechnoClass::Target_Something_Nearby -- Handles finding and assigning a nearby target.    *
 *   TechnoClass::TechnoClass -- Constructor for techno type objects.                          *
 *   TechnoClass::TechnoClass -- Default constructor for techno objects.                       *
 *   TechnoClass::Techno_Draw_Object -- General purpose draw object routine.                   *
 *   TechnoClass::Threat_Range -- Returns the range to scan based on threat control.           *
 *   TechnoClass::Tiberium_Load -- Fetches the current tiberium load percentage.               *
 *   TechnoClass::Unlimbo -- Performs unlimbo process for all techno type objects.             *
 *   TechnoClass::Value -- Fetches the target value for this object.                           *
 *   TechnoClass::Visual_Character -- Determine the visual character of the object.            *
 *   TechnoClass::Weapon_Range -- Determines the maximum range for the weapon.                 *
 *   TechnoClass::What_Action -- Determines action to perform if cell is clicked on.           *
 *   TechnoClass::What_Action -- Determines what action to perform if object is selected.      *
 *   TechnoTypeClass::Cost_Of -- Fetches the cost of this object type.                         *
 *   TechnoTypeClass::Get_Cameo_Data -- Fetches the cameo image for this object type.          *
 *   TechnoTypeClass::Get_Ownable -- Fetches the ownable bits for this object type.            *
 *   TechnoTypeClass::Max_Passengers -- Fetches the maximum passengers allowed.                *
 *   TechnoTypeClass::Repair_Cost -- Fetches the cost to repair one step.                      *
 *   TechnoTypeClass::Repair_Step -- Fetches the health to repair one step.                    *
 *   TechnoTypeClass::TechnoTypeClass -- Constructor for techno type objects.                  *
 *   TechnoTypeClass::Time_To_Build -- Fetches the time to build this object.                  *
 *   TechnoTypeClass::Raw_Cost -- Fetches the raw (base) cost of the object.                   *
 *   TechnoClass::Refund_Amount -- Returns with the money to refund if this object is sold.    *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include	"function.h"


/***************************************************************************
**	Cloaking control values.
*/
#define	MAX_UNCLOAK_STAGE		38
#define	UNCLOAK_VIS_TIME		(1*TICKS_PER_SECOND)


/***************************************************************************
**	Which shape to use depending on which facing is controlled by these arrays.
*/
int const TechnoClass::BodyShape[32] = {0,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1};


/***********************************************************************************************
 * TechnoTypeClass::TechnoTypeClass -- Constructor for techno type objects.                    *
 *                                                                                             *
 *    This is the normal constructor for techno type objects. It is called in the process of   *
 *    constructing all the object type (constant) data for the various techno type objects.    *
 *                                                                                             *
 * INPUT:   see below...                                                                       *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
TechnoTypeClass::TechnoTypeClass(
		int type,
		int name,
		char const *ininame,
		unsigned char level,
		long pre,
		bool is_leader,
		bool is_scanner,
		bool is_nominal,
		bool is_transporter,
		bool is_flammable,
		bool is_crushable,
		bool is_stealthy,
		bool is_selectable,
		bool is_legal_target,
		bool is_insignificant,
		bool is_immune,
		bool is_theater,
		bool is_twoshooter,
		bool is_turret_equipped,
		bool is_active_targeter,
		bool is_ballistic_aim,
		bool is_repairable,
		bool is_buildable,
		bool is_crew,
		bool is_spy,
		bool Is_spy_detector,
		bool is_civilian,
		int ammo,
		unsigned short strength,
		MPHType maxspeed,
		int sightrange,
		int cost,
		int scenario,
		int risk,
		int reward,
		int ownable,
		WeaponType primary,
		WeaponType secondary,
		int weapon_offset,
		int primary_barrel_length,
		int secondary_barrel_length,
		ArmorType armor) :
	ObjectTypeClass(	true,
							is_flammable,
							is_crushable,
							is_stealthy,
							is_selectable,
							is_legal_target,
							is_insignificant,
							is_immune,
							name,
							ininame,
							armor,
							strength)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("TechnoTypeClass::TechnoTypeClass(...)");
#endif
	Type = type;
	Level = level;
	Pre = pre;
	MaxAmmo = ammo;
	MaxSpeed = maxspeed;
	CameoData = NULL;
	Primary = primary,
	Secondary = secondary,
	// Nyerguds's C&C Patch Project v1.04: Migrated turret info to TechnoTypeClass.
	WeaponOffset = weapon_offset;
	BarrelLengthPrimary = primary_barrel_length;
	BarrelLengthSecondary = secondary_barrel_length;
	Cost = cost;
	IsLeader = is_leader;
	IsScanner = is_scanner;
	IsTransporter = is_transporter;
	IsTwoShooter = is_twoshooter;
	IsBuildable = is_buildable;
	IsCrew = is_crew;
	IsTheater = is_theater;
	IsRepairable = is_repairable;
	IsTurretEquipped = is_turret_equipped;
	IsActiveTargeter= is_active_targeter;
	IsBallisticAim = is_ballistic_aim;
	IsNominal = is_nominal;
	IsSpy = is_spy;
	IsSpyDetector = Is_spy_detector;
	IsCivilian = is_civilian;
	Ownable = ownable;
	Risk = risk; // not actually used; overwritten by Recalculate_Risk();
	Reward = reward;
	Scenario = scenario;
	SightRange = sightrange;
	Recalculate_Risk();
}


/***********************************************************************************************
 * TechnoTypeClass::Recalculate_Risk -- Recalculates "Risk" value based on primary weapon.     *
 *                                                                                             *
 *    This routine is used to recalculate the Risk value for this object, and store it in      *
 *    the object. Units risk value  is based on the type of weapon it has, and the rate of     *
 *    fire it shoots at.                                                                       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   02/16/2026 MM  : Split off into new function to allow calling it after weapon is changed. *
 *=============================================================================================*/
void TechnoTypeClass::Recalculate_Risk(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoTypeClass::Recalculate_Risk(void)");
#endif
	/*
	** Units risk value is based on the type of weapon it has, and the
	** rate of fire it shoots at.
	*/
	Risk = 0;
	if (Primary != WEAPON_NONE) {
		Risk = (Weapons[Primary].Attack * (Weapons[Primary].Range >> 4)) / Weapons[Primary].ROF;
	}
}


/***********************************************************************************************
 * TechnoTypeClass::Raw_Cost -- Fetches the raw (base) cost of the object.                     *
 *                                                                                             *
 *    This routine is used to find the underlying cost for this object. The underlying cost    *
 *    does not include any free items that normally come with the object when purchased        *
 *    directly. Example: The raw cost of a refinery is the normal cost minus the cost of a     *
 *    harvester.                                                                               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the credit cost of the base object type.                              *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/13/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoTypeClass::Raw_Cost(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoTypeClass::Raw_Cost(void) const");
#endif
	return(Cost);
}


/***********************************************************************************************
 * TechnoTypeClass::Get_Ownable -- Fetches the ownable bits for this object type.              *
 *                                                                                             *
 *    This routine will return the ownable bits for this object type. The ownable bits are     *
 *    a bitflag composite of the houses that can own (build) this object type.                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the ownable bits for this object type.                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
unsigned short TechnoTypeClass::Get_Ownable(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("unsigned short TechnoTypeClass::Get_Ownable(void) const");
#endif
	return(Ownable);
}


/***********************************************************************************************
 * TechnoTypeClass::Time_To_Build -- Fetches the time to build this object.                    *
 *                                                                                             *
 *    This routine will return the time it takes to construct this object. Usually the time    *
 *    to produce is directly related to cost.                                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the time to produce this object type. The time is expressed in the    *
 *          form of game ticks.                                                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoTypeClass::Time_To_Build(HousesType house) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoTypeClass::Time_To_Build(HousesType house) const");
#endif
	int cost = Raw_Cost();

	/*
	**	For computer controlled buildings, slow down production on
	**	cheaper buildings.
	*/
	if (!Special.IsDifficult &&
		GameToPlay == GAME_NORMAL &&
		What_Am_I() == RTTI_BUILDINGTYPE &&
		PlayerPtr->Class->House != house) {

		cost = (cost + (Special.IsEasy ? 4000 : 2000)) / 2;
	}

	/*
	**	Fudge factor, so that Nod builds a bit faster if the object must be delivered to
	**	an airfield.
	*/
	if (What_Am_I() == RTTI_UNITTYPE && !(Ownable & HOUSEF_GOOD)) {
		return (cost - (cost/4));
	}

	return(cost);
}


/***********************************************************************************************
 * TechnoTypeClass::Cost_Of -- Fetches the cost of this object type.                           *
 *                                                                                             *
 *    This routine will return the cost to produce an object of this type.                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the cost to produce one object of this type.                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoTypeClass::Cost_Of(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoTypeClass::Cost_Of(void) const");
#endif
	return(Cost);
}


/***********************************************************************************************
 * TechnoTypeClass::Enemy_Name -- Fetches the name to show for an enemy of this type.          *
 *                                                                                             *
 *    This routine will return with the name (as a text number) to show for an enemy           *
 *    of this type. Typically, this is always the same per TechnoType implementation.          *
 *    TechnoTypeClass::Enemy_Name - Created for Nyerguds's C&C Patch Project v1.04.            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the full name to use for this techno if it is an enemy.               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/04/2026 MM  : Created.                                                                 *
 *=============================================================================================*/
int TechnoTypeClass::Enemy_Name(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoTypeClass::Enemy_Name(void) const");
#endif
	return(Full_Name());
}


/***********************************************************************************************
 * TechnoTypeClass::Get_Cameo_Data -- Fetches the cameo image for this object type.            *
 *                                                                                             *
 *    This routine will fetch the cameo (sidebar small image) shape of this object type.       *
 *    If there is no cameo data available (typical for non-producable units), then NULL will   *
 *    be returned.                                                                             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the cameo data for this object type if present.          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void const * TechnoTypeClass::Get_Cameo_Data(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void const * TechnoTypeClass::Get_Cameo_Data(void) const");
#endif
	return(CameoData);
}


/***********************************************************************************************
 * TechnoTypeClass::Cameo_Is_Theater_Shape -- should cameo be cached as theater data?          *
 *                                                                                             *
 *    This routine will return whether the cameo data should be cached as theater data.        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns whether the cameo data should be cached as theater data.                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoTypeClass::Cameo_Is_Theater_Shape(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoTypeClass::Cameo_Is_Theater_Shape(void) const");
#endif
	return(CameoIsTheaterShape);
}


/***********************************************************************************************
 * TechnoTypeClass::Get_Spy_Cameo_Data -- Fetches the cameo image for this object type.        *
 *                                                                                             *
 *    This routine will fetch the spy cameo (battlefield small image) shape of this            *
 *    object type. If there is no cameo data available (typical for non-producable units),     *
 *    then NULL will be returned.                                                              *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the spy cameo data for this object type if present.      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void const * TechnoTypeClass::Get_Spy_Cameo_Data(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void const * TechnoTypeClass::Get_Spy_Cameo_Data(void) const");
#endif
	return(SpyCameoData);
}


/***********************************************************************************************
 * TechnoTypeClass::Remap_Table -- Fetches the appropriate remap table to use.                 *
 *                                                                                             *
 *    This routine is used to fetch the appropriate remap table to use for this type.          *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the remap table to use for this object type.             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void const * TechnoTypeClass::Remap_Table(HouseClass * house, bool blushing) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void const * TechnoTypeClass::Remap_Table(HouseClass * house, bool blushing) const");
#endif
	return(house->Remap_Table(blushing, false));
}


/***********************************************************************************************
 * TechnoTypeClass::Cameo_Remap_Table -- Fetches the appropriate remap table for its cameo.    *
 *                                                                                             *
 *    This routine is used to fetch the appropriate remap table to use for the cameo of        *
 *    this object.                                                                             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the remap table to use for this object's cameo.          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/17/2026 MM  : Created.                                                                 *
 *=============================================================================================*/
void const * TechnoTypeClass::Cameo_Remap_Table(HouseClass * house, bool blushing) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void const * TechnoTypeClass::Cameo_Remap_Table(HouseClass * house, bool blushing) const");
#endif
	if (Get_Resolution_Shift()) return(blushing ? &Map.FadingLight[0] : NULL);
	return(Remap_Table(house, blushing));
}


/***********************************************************************************************
 * TechnoTypeClass::Spy_Cameo_Remap_Table -- Fetches appropriate remap table for its spy cameo.*
 *                                                                                             *
 *    This routine is used to fetch the appropriate remap table to use for the production      *
 *    spying cameo of this object.                                                             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the remap table to use for this object's cameo.          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/17/2026 MM  : Created.                                                                 *
 *=============================================================================================*/
void const * TechnoTypeClass::Spy_Cameo_Remap_Table(HouseClass * house) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void const * TechnoTypeClass::Spy_Cameo_Remap_Table(HouseClass * house) const");
#endif
	return(Remap_Table(house, false));
}


/***********************************************************************************************
 * TechnoTypeClass::Spy_Cameo_Is_Theater_Shape -- should spy cameo be cached as theater data?  *
 *                                                                                             *
 *    This routine will return whether the spy cameo data should be cached as theater data.    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns whether the spy cameo data should be cached as theater data.               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/19/2025 MM  : Created.                                                                 *
 *=============================================================================================*/
bool TechnoTypeClass::Spy_Cameo_Is_Theater_Shape(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoTypeClass::Spy_Cameo_Is_Theater_Shape(void) const");
#endif
	return(SpyCameoIsTheaterShape);
}


/***********************************************************************************************
 * TechnoTypeClass::Repair_Cost -- Fetches the cost to repair one step.                        *
 *                                                                                             *
 *    This routine will return the cost to repair one step. At the TechnoTypeClass level,      *
 *    this merely serves as a placeholder function. The derived classes will provide a         *
 *    functional version of this routine.                                                      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the cost to repair one step.                                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoTypeClass::Repair_Cost(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoTypeClass::Repair_Cost(void) const");
#endif
	return(0);
}


/***********************************************************************************************
 * TechnoTypeClass::Repair_Step -- Fetches the health to repair one step.                      *
 *                                                                                             *
 *    This routine merely serves as placeholder virtual function. The various type classes     *
 *    will override this routine to return the number of health points to repair in one        *
 *    "step".                                                                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of health points to repair in one step.                    *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoTypeClass::Repair_Step(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoTypeClass::Repair_Step(void) const");
#endif
	return(0);
}


/***********************************************************************************************
 * TechnoTypeClass::Heap_Overflow -- Checks if heap of specified technotype is overflowing.    *
 *                                                                                             *
 *    This static routine checks if the heap for a certain construction option is overflowing. *
 *    This can be used to gray out the construction options in the sidebar.                    *
 *    This was created for Nyerguds's C&C Patch Project v1.04, to reactivate / repair the      *
 *    "Unable to build more" logic.                                                            *
 *                                                                                             *
 * INPUT:   type  -- The type of object to check the heap for.                                 *
 *                                                                                             *
 * OUTPUT:  Returns true if the heap for the specified type is currently fully filled.         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/04/2026 MM  : Created.                                                                 *
 *=============================================================================================*/
bool TechnoTypeClass::Is_Heap_Full(RTTIType type) {
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoTypeClass::Heap_Overflow(RTTIType type)");
#endif
	switch (type) {
		case RTTI_INFANTRY:
		case RTTI_INFANTRYTYPE:
			return Infantry.IsFull();
		case RTTI_UNIT:
		case RTTI_UNITTYPE:
			return Units.IsFull();
		case RTTI_AIRCRAFT:
		case RTTI_AIRCRAFTTYPE:
			return Aircraft.IsFull();
		case RTTI_BUILDING:
		case RTTI_BUILDINGTYPE:
			return Buildings.IsFull();
	}
	return false;
}


#ifdef SCENARIO_EDITOR
/***********************************************************************************************
 * TechnoTypeClass::Display -- Displays a generic version of the techno type.                  *
 *                                                                                             *
 *    This routine is used by the scenario editor to display a generic version of the object   *
 *    type. This is displayed in the object selection dialog box.                              *
 *                                                                                             *
 * INPUT:   x,y      -- The coordinates to draw the object at (centered).                      *
 *                                                                                             *
 *          window   -- The window to base the coordinates upon.                               *
 *                                                                                             *
 *          house    -- The owner of this generic techno object.                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/26/1994 JLB : Created (originally on AircraftTypeClass)                                *
 *=============================================================================================*/
void TechnoTypeClass::Display(int x, int y, WindowNumberType window, HousesType house) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoTypeClass::Display(int x, int y, WindowNumberType window, HousesType house) const");
#endif
	if (house == HOUSE_NONE) return;
	HouseClass * houseobj = HouseClass::As_Pointer(house);
	void const * ptr = Get_Cameo_Data();
	void const * remap = Cameo_Remap_Table(houseobj, false);
	void const * ghost = NULL;
	bool istheater = CameoIsTheaterShape;
	int shape = 0;
	if (!ptr) {
		ptr = Get_Image_Data();
		remap = Remap_Table(houseobj, false);
		ghost = Map.UnitShadow;
		shape = Showcase_Frame();
		istheater = ImageIsTheaterShape;
	}
	if (ptr) {
		IsTheaterShape = istheater;
		CC_Draw_Shape(ptr, shape, x, y, window,
			SHAPE_CENTER|SHAPE_WIN_REL|(remap ? SHAPE_FADING:SHAPE_NORMAL)|(ghost ? SHAPE_GHOST:SHAPE_NORMAL),
			remap, ghost);
		IsTheaterShape = false;
	}
}
#endif


#ifdef CHEAT_KEYS
/***********************************************************************************************
 * TechnoClass::Debug_Dump -- Displays the base class data to the monochrome screen.           *
 *                                                                                             *
 *    This routine is used to dump the status of the object class to the monochrome screen.    *
 *    This display can be used to track down or prevent bugs.                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/02/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Debug_Dump(MonoClass *mono) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Debug_Dump(MonoClass *mono) const");
#endif
	mono->Set_Cursor(0,0);mono->Printf("(%04X)p=%d,d=%d", House->Power_Fraction(), House->Power, House->Drain);
//	mono->Set_Cursor(0,0);mono->Printf("(%d)", House->Blockage);
	mono->Text_Print("X", 16 + (IsALoaner?2:0), 11);
	mono->Text_Print("X", 16 + (IsLocked?2:0), 9);

	mono->Text_Print("X", 16 + (IsInRecoilState?2:0), 17);
	mono->Text_Print("X", 16 + (IsTethered?2:0), 8);
	mono->Text_Print("X", 16 + (IsOwnedByPlayer?2:0), 5);
	mono->Text_Print("X", 16 + (IsDiscoveredByPlayer?2:0), 6);
//	mono->Text_Print("X", 16 + (IsALemon?2:0), 9);
	mono->Set_Cursor(28, 7);mono->Printf("%2d", Arm);
	mono->Set_Cursor(34, 1);mono->Printf("%04X", TarCom);
	mono->Set_Cursor(29, 3);mono->Printf("%02X", PrimaryFacing.Current());

	FlasherClass::Debug_Dump(mono);
	StageClass::Debug_Dump(mono);
	RadioClass::Debug_Dump(mono);
}
#endif


/***********************************************************************************************
 * TechnoClass::TechnoClass -- Default constructor for techno objects.                         *
 *                                                                                             *
 *    This default constructor for techno objects is used to reset all internal variables to   *
 *    their default state.                                                                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/09/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
TechnoClass::TechnoClass(void) :
	TarCom(TARGET_NONE),
	House(0)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("TechnoClass::TechnoClass(void)");
#endif
	Arm = 0;
	ActiveDetection = 0;
	Ammo = -1;
	PurchasePrice = 0;
	IsTickedOff = false;
	Cloak = UNCLOAKED;
	CloakingDevice.Set_Stage(1);
	CloakingDevice.Set_Rate(0);
	IsCloakable = false;
	IsALemon = false;
	IsALoaner = false;
	IsDiscoveredByPlayer = false;
	IsDiscoveredByComputer = false;
	IsInRecoilState = false;
	IsLeader = false;
	IsLocked = false;
	IsOwnedByPlayer = false;
	IsSecondShot = true;
	IsTethered = false;
	SuspendedTarCom = TARGET_NONE;
	PrimaryFacing.Set(DIR_N);
}


/***********************************************************************************************
 * TechnoClass::Revealed -- Handles revealing an object to the house specified.                *
 *                                                                                             *
 *    When a unit moves out from under the shroud or when it gets delivered into already       *
 *    explored terrain, then it must be "revealed". Objects that are revealed may be           *
 *    announced to the player. The discovered bit updated accordingly.                         *
 *                                                                                             *
 * INPUT:   house -- The house that this object is revealed to.                                *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/02/1994 JLB : Created.                                                                 *
 *   12/27/1994 JLB : Discovered trigger event processing.                                     *
 *=============================================================================================*/
bool TechnoClass::Revealed(HouseClass * house)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Revealed(HouseClass * house)");
#endif
	if (house == PlayerPtr && IsDiscoveredByPlayer) return(false);
	if (house != PlayerPtr && IsDiscoveredByComputer) return(false);

	if (RadioClass::Revealed(house)) {

		/*
		**	An enemy object that is discovered will go into hunt mode if
		**	its current mission is to ambush.
		*/
		// Nyerguds's TUC Quick Fix Patch v1.03: ambush
		if (!House->IsHuman && Mission == MISSION_AMBUSH) {
			Assign_Mission(MISSION_HUNT);
		}

		if (house == PlayerPtr) {

			if (!IsOwnedByPlayer) {

				/*
				**	If there is a trigger event associated with this object, then process
				**	it for discovery purposes.
				*/
				if (Trigger) {
					Trigger->Spring(EVENT_DISCOVERED, this);
				}

				/*
				**	Alert the enemy house to presence of the friendly side.
				*/
				House->IsDiscovered = true;

			} else {

				/*
				**	A newly revealed object will always perform a look operation.
				**	Ensure that the building is set as Discovered here so it doesn't rediscover itself.
				*/
				if (house == PlayerPtr) IsDiscoveredByPlayer = true;
				if (house != PlayerPtr) IsDiscoveredByComputer = true;
				Look();
			}
		}

		if (house == PlayerPtr) IsDiscoveredByPlayer = true;
		if (house != PlayerPtr) IsDiscoveredByComputer = true;

		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * TechnoClass::Hidden -- Returns the object back into the hidden state.                       *
 *                                                                                             *
 *    This routine is called for every object that returns to the darkness shroud or when      *
 *    it gets destroyed. This also occurs when an object enters another (such as infantry      *
 *    entering a transport helicopter).                                                        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/02/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Hidden(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Hidden(void)");
#endif
	if (!IsDiscoveredByPlayer) return;
	if (!House->IsHuman) {
		IsDiscoveredByPlayer = false;
	}
}


/***********************************************************************************************
 * TechnoClass::Mark -- Handles marking of techno objects.                                     *
 *                                                                                             *
 *    On the Techno-level, marking handles transmission of the redraw command to any object    *
 *    that it is 'connected' with. This only occurs during loading and unloading.              *
 *                                                                                             *
 * INPUT:   mark  -- The marking method. This routine just passes this on to base classes.     *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/17/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Mark(MarkType mark)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Mark(MarkType mark)");
#endif
	if (RadioClass::Mark(mark)) {
		/*
		**	When redrawing an object, if there is another object teathered to this one,
		**	redraw it as well.
		*/
		if (IsTethered) {
			Transmit_Message(RADIO_REDRAW);
		}
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * TechnoClass::Receive_Message -- Handles inbound message as appropriate.                     *
 *                                                                                             *
 *    This routine is used to handle inbound radio messages. It only handles those messages    *
 *    that deal with techno objects. Typically, these include loading and unloading.           *
 *                                                                                             *
 * INPUT:   from     -- Pointer to the originator of the radio message.                        *
 *                                                                                             *
 *          message  -- The inbound radio message.                                             *
 *                                                                                             *
 *          param    -- Reference to optional parameter that might be used to transfer         *
 *                      more information than is possible with the simple radio message        *
 *                      type.                                                                  *
 *                                                                                             *
 * OUTPUT:  Returns with the radio response.                                                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/17/1994 JLB : Created.                                                                 *
 *   06/17/1995 JLB : Handles tether contact messages.                                         *
 *=============================================================================================*/
RadioMessageType TechnoClass::Receive_Message(RadioClass * from, RadioMessageType message, long & param)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("RadioMessageType TechnoClass::Receive_Message(RadioClass * from, RadioMessageType message, long & param)");
#endif
	switch (message) {

		/*
		**	Just received instructions to attack the specified target.
		*/
		case RADIO_ATTACK_THIS:
			if (Techno_Type_Class()->Primary != WEAPON_NONE) {
				Assign_Target(param);
				Assign_Mission(MISSION_ATTACK);
				return(RADIO_ROGER);
			}
			break;

		/*
		**	Establish a tethered connection to the object in radio contact.
		*/
		case RADIO_TETHER:
			if (!IsTethered) {
				IsTethered = true;
				Transmit_Message(RADIO_TETHER, from);
				return(RADIO_ROGER);
			}
			break;

		/*
		**	Break the tethered connection to the object in radio contact.
		*/
		case RADIO_UNTETHER:
			if (IsTethered) {
				IsTethered = false;
				Transmit_Message(RADIO_UNTETHER, from);
				return(RADIO_ROGER);
			}
			break;

		/*
		**	A teathered unit has reached it's destination. All is
		**	clear, so radio contact can be broken.
		*/
		case RADIO_UNLOADED:
			Transmit_Message(RADIO_UNTETHER, from);
			return(Transmit_Message(RADIO_OVER_OUT, from));

		/*
		**	When this message is received, it means that the other object
		**	has already turned its radio off. Turn this radio off as well.
		*/
		case RADIO_OVER_OUT:
			Transmit_Message(RADIO_UNTETHER, from);
			RadioClass::Receive_Message(from, message, param);
			return(RADIO_ROGER);

		/*
		**	Request to be informed when unloaded. This message is transmitted
		**	by the transport unit to the transported unit as it is about to be
		**	unloaded. It is saying, "All is clear. Drive off now."
		*/
		case RADIO_UNLOAD:
		case RADIO_BACKUP_NOW:
		case RADIO_HOLD_STILL:
			Transmit_Message(RADIO_TETHER, from);
			RadioClass::Receive_Message(from, message, param);
			return(RADIO_ROGER);

		/*
		**	Handle reloading one ammo point for this unit.
		*/
		case RADIO_RELOAD:
			if (Ammo == Techno_Type_Class()->MaxAmmo) return(RADIO_NEGATIVE);
			Ammo++;
			if (Ammo == Techno_Type_Class()->MaxAmmo) {
				if (IsOwnedByPlayer) {
					if (IsSelected && AllowVoice && !Options.NoServiceDoneVoice) {
						Response_Ready();
					} else  if (!Options.NoServiceDoneBeep) {
						Sound_Effect(VOC_TARGET, 0, 0);
					}
				}
			}
			return(RADIO_ROGER);

		/*
		**	Handle repair of this unit.
		*/
		case RADIO_REPAIR:
			if (/*param > 0 &&*/ Health_Ratio() < 0x0100) {
				int cost = Techno_Type_Class()->Repair_Cost();
//				int cost = Fixed_To_Cardinal(Techno_Type_Class()->Repair_Cost(), param);
				cost = MAX(cost, 1);
				int step = Techno_Type_Class()->Repair_Step();
//				int step = Fixed_To_Cardinal(Techno_Type_Class()->Repair_Step(), param);
				step = MAX(step, 1);
				if (House->Available_Money() >= cost) {
#ifdef OBSOLETE
					if (Health_Ratio() >= 0x0100) {
						Strength = Class_Of().MaxStrength;
						from->Scatter(true);
						return(RADIO_NEGATIVE);
					}
#endif
					House->Spend_Money(cost);
					Strength = MIN(Class_Of().MaxStrength, Strength + step);
					if (Health_Ratio() == 0x0100 && IsOwnedByPlayer) {
						if (IsSelected && AllowVoice && !Options.NoServiceDoneVoice) {
							Response_Ready();
						} else if (!Options.NoServiceDoneBeep) {
							Sound_Effect(VOC_TARGET, 0, 0);
						}
					}
					return(RADIO_ROGER);
				}
			}
			break;

		default:
			break;
	}
	return(RadioClass::Receive_Message(from, message, param));
}


/***********************************************************************************************
 * TechnoClass::TechnoClass -- Constructor for techno type objects.                            *
 *                                                                                             *
 *    This constructor sets the owner of this object and its strength. Any object not owned    *
 *    by the player is marked as a loaner. This is a special flag that indicates off-map       *
 *    movement is allowed. The flag is cleared when the object finally enters the map.         *
 *                                                                                             *
 * INPUT:   house    -- The house (owner) of this object.                                      *
 *                                                                                             *
 *          strength -- The strength to assign to this object.                                 *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/17/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
TechnoClass::TechnoClass(HousesType house) :
	House(HouseClass::As_Pointer(house)),
	TarCom(TARGET_NONE)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("TechnoClass::TechnoClass(HousesType house)");
#endif
	Arm = 0;
	ActiveDetection = 0;
	Ammo = -1;
	PurchasePrice = 0;
	IsTickedOff = false;
	Cloak = UNCLOAKED;
	CloakingDevice.Set_Stage(1);
	CloakingDevice.Set_Rate(0);
	IsCloakable = false;
	IsALemon = false;
	IsALoaner = false;
	IsDiscoveredByComputer = false;
	IsOwnedByPlayer = (house == PlayerPtr->Class->House);
	IsDiscoveredByPlayer = false;
	IsInRecoilState = false;
	IsLeader = false;
	IsLocked = false;
	IsSecondShot = false;
	IsTethered = false;

	SuspendedTarCom = TARGET_NONE;

	PrimaryFacing.Set(DIR_N);
}


/***********************************************************************************************
 * TechnoClass::Per_Cell_Process -- Handles once-per-cell operations for techno type objects.  *
 *                                                                                             *
 *    This routine handles marking a game object as not a loaner. It is set only if the unit   *
 *    is not player owned and is on the regular map. This is necessary so that enemy objects   *
 *    can exist off-map but as soon as they move onto the map, are flagged so that can never   *
 *    leave it again.                                                                          *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/17/1994 JLB : Created.                                                                 *
 *   10/26/94   JLB : Handles scanner units.                                                   *
 *   12/27/1994 JLB : Checks for an processes any trigger in cell.                             *
 *=============================================================================================*/
void TechnoClass::Per_Cell_Process(bool /*center*/)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Per_Cell_Process(bool /*center*/)");
#endif
	CELL cell = Coord_Cell(Center_Coord());

	/*
	**	When enemy units enter the proper map area from off map, they are
	**	flagged so that they won't travel back off the map again.
	*/
	if (Map.In_Radar(cell)) {

		if (What_Am_I() == RTTI_UNIT) {
			UnitClass * u = (UnitClass *)this;

			// Nyerguds's C&C Patch Project v1.04: Fix reinforced gunboats.
			//if (*u != UNIT_HOVER && *u != UNIT_GUNBOAT) {
			if (*u != UNIT_HOVER) {
				IsLocked = true;
			}
		} else {
			IsLocked = true;
		}
	}

	/*
	**	If this object somehow moves into mapped terrain, but is not yet
	**	discovered, then flag it to be discovered.
	*/
	if (!IsDiscoveredByPlayer && Map[cell].IsVisible) {
		Revealed(PlayerPtr);
	}
}


/***********************************************************************************************
 * TechnoClass::Draw_It -- Draws the health bar (if necessary).                                *
 *                                                                                             *
 *    This routine will draw the common elements for techno type objects. This element is      *
 *    the health bar. The main game object has already been rendered by the time this          *
 *    routine is called.                                                                       *
 *                                                                                             *
 * INPUT:   x,y   -- The coordinate of the center of the unit.                                 *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/17/1994 JLB : Created.                                                                 *
 *   10/26/94   JLB : Knows about radar scanned cells.                                         *
 *   12/13/1994 JLB : Clips health bar against map edge.                                       *
 *   01/23/1995 JLB : Dynamic selected object rectangle.                                       *
 *=============================================================================================*/
void TechnoClass::Draw_It(int x, int y, WindowNumberType window)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Draw_It(int x, int y, WindowNumberType window)");
#endif
	Clear_Redraw_Flag();
	if (IsSelected || (Special.IsBarOn && (House == PlayerPtr || Cloak != CLOAKED))) {
		GraphicViewPortClass draw_window(	LogicPage->Get_Graphic_Buffer(),
														WindowList[window][WINDOWX] << 3 + LogicPage->Get_XPos(),
														WindowList[window][WINDOWY] + LogicPage->Get_YPos(),
														WindowList[window][WINDOWWIDTH] << 3,
														WindowList[window][WINDOWHEIGHT]);

		/*
		**	Fetch the dimensions of the object. These dimensions will be used to draw
		**	the selection box and the health bar.
		*/
		int width,height;
		Class_Of().Dimensions(width, height);

		if (Strength && (House->Is_Ally(PlayerPtr) || Special.IsHealthBar)) {
			unsigned 	ratio = Health_Ratio();
			int			pwidth;		// Pixel width of bar interior.
			int			color;		// The color to give the interior of the bargraph.

			int xx = x-width/2;
			int yy = y-height/2;

			/*
			**	Draw the outline of the bargraph.
			*/
			draw_window.Remap(xx+1, yy+1, width-2, 3-1, Map.FadingShade);
			draw_window.Draw_Rect(xx, yy, xx+width-1, yy+3, BLACK);

			/*
			**	Determine the width of the interior strength
			**	graph.
			*/
			pwidth = Fixed_To_Cardinal(width-3, ratio);

			pwidth = Bound(pwidth, 1, width-3);

			color = LTGREEN;
			if (ratio < 0x7F) {
				color = YELLOW;
			}
			if (ratio < 0x3F) {
				color = RED;
			}
			draw_window.Fill_Rect(xx+1, yy+1, xx+1+pwidth, yy+(3-1), color);
		}

		/*
		**	Draw the selected object graphic.
		*/
		if (IsSelected) {
			int fudge = (House->Is_Ally(PlayerPtr) || Special.IsHealthBar) ? 4 : 0;
			int lx = width/2;
			int ly = height/2;
			int lefx = x-lx;
			int topy = y-ly + fudge;
			int ritx = lefx + width - 1;
			int boty = y-ly + height - 1;

			int dx = width/5;
			int dy = height/5;

			// Upper left corner.
			draw_window.Draw_Line(lefx, topy, lefx+dx, topy, WHITE);
			draw_window.Draw_Line(lefx, topy, lefx, topy+dy, WHITE);

			// Upper right corner.
			draw_window.Draw_Line(ritx, topy, ritx-dx, topy, WHITE);
			draw_window.Draw_Line(ritx, topy, ritx, topy+dy, WHITE);

			// Lower right corner.
			draw_window.Draw_Line(ritx, boty, ritx-dx, boty, WHITE);
			draw_window.Draw_Line(ritx, boty, ritx, boty-dy, WHITE);

			// Lower left corner.
			draw_window.Draw_Line(lefx, boty, lefx+dx, boty, WHITE);
			draw_window.Draw_Line(lefx, boty, lefx, boty-dy, WHITE);

			if (House->Is_Ally(PlayerPtr)) {
				Draw_Pips(lefx, boty, window);
			}
		}
	}
}


/***********************************************************************************************
 * TechnoClass::Unlimbo -- Performs unlimbo process for all techno type objects.               *
 *                                                                                             *
 *    This routine handles the common operation between techno objects when they are           *
 *    unlimboed. This includes revealing the map.                                              *
 *                                                                                             *
 * INPUT:   coord    -- The coordinate to unlimbo object at.                                   *
 *                                                                                             *
 *          dir (optional) -- initial facing direction for this object                         *
 *                                                                                             *
 * OUTPUT:  bool; Was the unlimbo successful?                                                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/14/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Unlimbo(COORDINATE coord, DirType dir)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Unlimbo(COORDINATE coord, DirType dir)");
#endif
	if (RadioClass::Unlimbo(coord, dir)) {
		PrimaryFacing = dir;
		Enter_Idle_Mode(true);
		Commence();

		IsLocked = Map.In_Radar(Coord_Cell(coord));
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * UnitClass::Look -- Perform map revelation from a unit's position.                           *
 *                                                                                             *
 *    Reveal the map around the specified unit with the sighting range                         *
 *    associated with the specified unit.                                                      *
 *                                                                                             *
 * INPUT:   incremental -- If looking is to process only the cells in the                      *
 *                         outer ring of the unit's search radius, then                        *
 *                         set this parameter to true. This method is                          *
 *                         quite a bit faster than processing all cells,                       *
 *                         but must be used with caution.                                      *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This is a relatively slow routine. Call ONLY when necessary.                    *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/08/1994 JLB : Created.                                                                 *
 *   07/12/2025 MM  : Basic functionality migrated from InfantryClass to higher level.         *
 *=============================================================================================*/
void TechnoClass::Look(bool incremental)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Look(bool incremental)");
#endif
	if (!IsInLimbo && IsOwnedByPlayer) {
		int sight = Techno_Type_Class()->SightRange;
		if (sight) {
			Map.Sight_From(Coord_Cell(Coord), sight, incremental);
		}
	}
}


/***********************************************************************************************
 * TechnoClass::In_Range -- Determines if specified target is within weapon range.             *
 *                                                                                             *
 *    This routine is used to compare the distance to the specified target with the range      *
 *    of the weapon. If the target is outside of weapon range, then false is returned.         *
 *                                                                                             *
 * INPUT:   target   -- The target to check if it is within weapon range.                      *
 *                                                                                             *
 *          which    -- Which weapon to use in determining range. 0=primary, 1=secondary.      *
 *                                                                                             *
 * OUTPUT:  bool; Is the specified target within weapon range?                                 *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/14/1994 JLB : Created.                                                                 *
 *   09/04/2025 MM  : Fixed range checks to be facing independent.                             *
 *=============================================================================================*/
bool TechnoClass::In_Range(TARGET target, int which) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::In_Range(TARGET target, int which) const");
#endif
	if (IsLocked && Target_Legal(target)) {
		int range = Weapon_Range(which, false, target);
		// Nyerguds's C&C Patch Project v1.04: Fixed range checks to be facing independent.
		COORDINATE tarcoord = As_Coord(target);
		if (::Distance(Fire_Coord(which, true, tarcoord), tarcoord) <= range) {
			return(true);
		}
	}
	return(false);
}


/***********************************************************************************************
 * TechnoClass::In_Range -- Determines if specified target is within weapon range.             *
 *                                                                                             *
 *    This routine will determine if the pointer to the target object passed into this         *
 *    routine is within weapon range.                                                          *
 *                                                                                             *
 * INPUT:   target   -- Pointer to the target object to check if within weapon range.          *
 *                                                                                             *
 *          which    -- Which weapon to use in determining range. 0=primary, 1=secondary.      *
 *                                                                                             *
 * OUTPUT:  bool; Is the target within weapon range?                                           *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/14/1994 JLB : Created.                                                                 *
 *   09/04/2025 MM  : Fixed range checks to be facing independent.                             *
 *=============================================================================================*/
bool TechnoClass::In_Range(ObjectClass const * target, int which) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::In_Range(ObjectClass const * target, int which) const");
#endif
	if (IsLocked && target) {
		int range = Weapon_Range(which, false, target->As_Target());
		// Nyerguds's C&C Patch Project v1.04: Fixed range checks to be facing independent.
		COORDINATE tarcoord = target->Center_Coord();
		if (::Distance(Fire_Coord(which, true, tarcoord), tarcoord) <= range) {
			return(true);
		}
	}
	return(false);
}


/***********************************************************************************************
 * TechnoClass::In_Range -- Determines if the specified coordinate is within range.            *
 *                                                                                             *
 *    Use this routine to determine if the specified coordinate is within weapon range.        *
 *                                                                                             *
 * INPUT:   coord    -- The coordinate to examine against the object to determine range.       *
 *                                                                                             *
 *          which    -- The weapon to consider when determining range. 0=primary, 1=secondary. *
 *                                                                                             *
 * OUTPUT:  bool; Is the weapon within range?                                                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/16/1995 JLB : Created.                                                                 *
 *   09/04/2025 MM  : Fixed range checks to be facing independent.                             *
 *=============================================================================================*/
bool TechnoClass::In_Range(COORDINATE coord, int which) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::In_Range(COORDINATE coord, int which) const");
#endif
	// Nyerguds's C&C Patch Project v1.04: Fixed range checks to be facing independent.
	// Creating a TARGET for a location can only take a cell number, not coords,
	// so an extra arg was added to correct that to the real coords.
	return(IsLocked && ::Distance(Fire_Coord(which, true, coord), coord) <= Weapon_Range(which));
}


/***********************************************************************************************
 * TechnoClass::Evaluate_Object -- Determines score value of specified object.                 *
 *                                                                                             *
 *    This routine is used to determing the score value (value as a potential target) of the   *
 *    object specified. This routine will check the specified object for all the various       *
 *    legality checks that threat scanning requires. This is the main workhorse routine for    *
 *    target searching.                                                                        *
 *                                                                                             *
 * INPUT:   method   -- The threat method requested. This is a combined bitflag value that     *
 *                      not only specified the kind of targets to consider, but how far away   *
 *                      they are allowed to be.                                                *
 *                                                                                             *
 *          mask     -- This is an RTTI mask to use for quickly eliminating object types.      *
 *                      The mask is created outside of this routine because this routine is    *
 *                      usually called from within a loop and this value is constant in that   *
 *                      context.                                                               *
 *                                                                                             *
 *          range    -- The range at which potential target objects are rejected.              *
 *                      0  = must be within weapon range.                                      *
 *                      >0 = must be within this lepton distance.                              *
 *                      <0 = range doesn't matter.                                             *
 *                                                                                             *
 *          object   -- Pointer to the object itself.                                          *
 *                                                                                             *
 *          value    -- Reference to the value variable that this routine will fill in. The    *
 *                      higher the value the more likely this object will be selected as best. *
 *                                                                                             *
 * OUTPUT:  Did the target pass all legality checks? If this value is returned true, then the  *
 *          value parameter will be filled in correctly.                                       *
 *                                                                                             *
 * WARNINGS:   This routine is time consuming. Don't call unless necessary.                    *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/30/1995 JLB : Created.                                                                 *
 *   07/14/1995 JLB : Forces SAM site to not fire on landed aircraft.                          *
 *=============================================================================================*/
bool TechnoClass::Evaluate_Object(ThreatType method, int mask, int range, TechnoClass const * object, int & value) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Evaluate_Object(ThreatType method, int mask, int range, TechnoClass const * object, int & value) const");
#endif
	/*
	**	An object in limbo can never be a valid target.
	*/
	if (object->IsInLimbo) return(false);

	/*
	**	Friendly units are never considered a good target. Bail if this
	**	object is a friend.
	*/
	if (House->Is_Ally(object)) return(false);

	/*
	**	If the object is farther away than allowed, bail.
	*/
	int dist = Distance(object);
	if (range > 0 && dist > range) return(false);
	if (range == 0 && !In_Range(object, 0) && !In_Range(object, 1)) return(false);

	/*
	**	If the object is not visible, then bail. Human controlled units
	**	are always considered to be visible.
	*/
	if (!object->IsOwnedByPlayer && !object->IsDiscoveredByPlayer && GameToPlay == GAME_NORMAL && object->What_Am_I() != RTTI_AIRCRAFT) {
		return(false);
	}

	/*
	**	Quickly eliminate all unit types that are not allowed according to the mask
	**	value.
	*/
	RTTIType otype = object->What_Am_I();
	if (!((1 << otype) & mask)) return(false);		// Mask failure.

	/*
	**	If the object is cloaked, then it isn't a legal target.
	*/
	if (object->Cloak == CLOAKED) return(false);

	/*
	**	Determine if the target is theoretically allowed to be a target. If
	**	not, then bail.
	*/
	TechnoTypeClass const * tclass = object->Techno_Type_Class();
	if (!tclass->IsLegalTarget) return(false);		// Legality failure.

	/*
	**	Never consider agent Delphi a valid target.
	*/
	if (tclass->IsSpy && !Techno_Type_Class()->IsSpyDetector) {
		return(false);
	}

	/*
	**	Special case so that SAM site doesn't fire on aircraft that are landed.
	*/
	if (otype == RTTI_AIRCRAFT && What_Am_I() == RTTI_BUILDING && *((BuildingClass *)this) == STRUCT_SAM) {
		if (((AircraftClass *)object)->Altitude == 0) return(false);
	}

	/*
	**	If only allowed to attack civilians, then eliminate all other types.
	*/
	if ((method & THREAT_CIVILIANS) && object->Owner() != HOUSE_NEUTRAL) {
		return(false);
	}

	/*
	**	If the scan is limited to capturable buildings only, then bail if the examined
	**	object isn't a capturable building.
	*/
	if ((method & THREAT_CAPTURE) && (otype != RTTI_BUILDING || !object->Can_Capture())) {
		return(false);
	}

	/*
	**	If not allowed to attack boats, then eliminate them from consideration.
	*/
	if (!(method & THREAT_BOATS) &&
			otype == RTTI_UNIT &&
			(((UnitTypeClass const *)tclass)->Speed == SPEED_HOVER || ((UnitTypeClass const *)tclass)->Speed == SPEED_FLOAT)) {
		return(false);
	}

	/*
	**	SPECIAL CASE: Friendly units won't automatically fire on buildings
	**	if the building is not aggressive.
	*/
	if (House->IsHuman && otype == RTTI_BUILDING && tclass->Primary == WEAPON_NONE) return(false);

	/*
	**	If the search is restricted to Tiberium processing objects, then
	**	perform the special qualification check now.
	*/
	if (method & THREAT_TIBERIUM) {
		switch (otype) {
			case RTTI_UNIT:
				if (!((UnitTypeClass const *)tclass)->IsToHarvest) return(false);
				break;

			case RTTI_BUILDING:
				if (!((BuildingTypeClass const *)tclass)->Capacity) return(false);
				break;

			default:
				return(false);
		}
	}

	/*
	**	If this target value is better than the previously recorded best
	**	target value then record this target for possible return as the
	**	best target available.
	*/
	int rawval = object->Value();
	value = rawval + object->Kills;

#ifdef ADVANCED
	/*
	**	Lessen threat as a factor of distance.
	*/
	if (rawval) {

		value = (value * 32000) / (((dist/ICON_LEPTON_W)*(dist/ICON_LEPTON_W))+1);

		//value = Fixed_To_Cardinal(value, Cardinal_To_Fixed(MAP_CELL_W*2, (MAP_CELL_W*2) - (dist/ICON_LEPTON_W)));
		//value = MAX(value, 2);

		if (value < MAP_CELL_W*2) value = dist/ICON_LEPTON_W;
		value = MAX(value, 1);
		return(true);
	}
	value = 0;
	return(false);

#else

	/*
	**	Lessen threat as a factor of distance.
	*/
	// Nyerguds's C&C Patch Project v1.04: Fixed threat scan code.
	// Fixed this code to not simply reduce everything to zero.
	if ((method & THREAT_DUMB) == THREAT_DUMB) {
		value = 0;
	} else if (value) {
		int lrange = range;
		if (lrange == -1) {
			// Full map scan. Set "range" to full map times 2.
			lrange = MAP_CELL_W * 2 * CELL_LEPTON_W;
		}	else if (lrange == 0) {
			// Scan in weapons range.
			lrange = MAX(Weapon_Range(0, true), Weapon_Range(1, true));
		}
		if (lrange != 0 && dist != 0) {
			value = value * lrange / dist;
		}
	}
	if (rawval) {
		value = MAX(value, 2);
	}
	return(true);
#endif
}


/***********************************************************************************************
 * TechnoClass::Evaluate_Cell -- Determine the value and object of specified cell.             *
 *                                                                                             *
 *    This routine will examine the specified cell and return with the potential target        *
 *    object it contains and the value of it. Use this routine when searching for threats.     *
 *                                                                                             *
 * INPUT:   method   -- The scan method to use for target searching.                           *
 *                                                                                             *
 *          mask     -- Prebuilt mask of object RTTI types acceptable for scanning.            *
 *                                                                                             *
 *          range    -- Scan range limit to use for elimination purposes. This ensures that    *
 *                      objects in the "corner" of a square scan get properly discarded.       *
 *                                                                                             *
 *          object   -- Pointer to object pointer to be filled in with the object at this      *
 *                      cell as a valid target.                                                *
 *                                                                                             *
 *          value    -- Reference to the value of the object in this cell. It will be set      *
 *                      according to the object's value.                                       *
 *                                                                                             *
 * OUTPUT:  Was a valid potential target found in this cell?                                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Evaluate_Cell(ThreatType method, int mask, CELL cell, int range, TechnoClass const * * object, int & value) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Evaluate_Cell(ThreatType method, int mask, CELL cell, int range, TechnoClass const * * object, int & value) const");
#endif
	*object = NULL;
	value = 0;

	/*
	**	If the cell is not on the legal map, then always ignore it.
	*/
	if (!Map.In_Radar(cell)) return(false);

	/*
	**	Fetch the techno object from the cell. If there is no
	**	techno object there, then bail.
	*/
	CellClass * cellptr = &Map[cell];
	TechnoClass const * tentative = (TechnoClass const *)cellptr->Cell_Occupier();
	while (tentative) {
		if (tentative->Is_Techno() && !House->Is_Ally(tentative)) break;
		tentative = (TechnoClass const *)tentative->Next;
	}
	
	// Nyerguds's C&C Patch Project v1.04: Threat scan on overlappers to not miss buildings.
	/*
	** Buildings give extra range inside their bounds. To compensate, check if any are present in the overlaps of the cell.
	*/
	if (!tentative) {
		for (int index = 0; index < sizeof(cellptr->Overlapper)/sizeof(cellptr->Overlapper[0]); index++) {
			ObjectClass const * overlapper = cellptr->Overlapper[index];
			if (overlapper && overlapper->What_Am_I() == RTTI_BUILDING) {
				tentative = (TechnoClass const *)overlapper;
			}
		}
	}
	if (!tentative ) return(false);
//	if (!tentative->Is_Techno()) return(false);
	*object = tentative;

	return(Evaluate_Object(method, mask, range, tentative, value));
}


/*
**	Nyerguds's C&C Patch Project v1.04: Update_Best_Object.
**	Refactored this to add sub-cell scan logic, and fix updating bestval
*/
void TechnoClass::Update_Best_Object(ThreatType method, int mask, CELL cell, int range, ObjectClass const ** bestobject, int & bestval) const {
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Update_Best_Object(ThreatType method, int mask, CELL cell, int range, ObjectClass const ** bestobject, int & bestval) const");
#endif
	TechnoClass const * object;
	int value;

	if (Evaluate_Cell(method, mask, cell, range, &object, value)) {
		if (value > bestval) {
			* bestobject = object;
			bestval = value;
		}
		// If this is a cell containing multiple infantry, scan through all of them.
		ObjectClass * nextObj = object->Next;
		while (nextObj && nextObj->Is_Techno()) {
			object = (TechnoClass *)nextObj;
			if (Evaluate_Object(method, mask, range, object, value)) {
				if (value > bestval) {
					* bestobject = object;
					bestval = value;
				}
			}
			nextObj = object->Next;
		}
	}
}

/***********************************************************************************************
 * TechnoClass::Greatest_Threat -- Determines best target given search criteria.               *
 *                                                                                             *
 *    This routine will scan game objects looking for the best target. It is used by the       *
 *    general target searching processes. The type of target scan to perform is controlled     *
 *    by the method control parameter.                                                         *
 *                                                                                             *
 * INPUT:   method   -- The method control parameter is used to control the type of target     *
 *                      scan performed. It consists of a series of bit flags (see ThreatType)  *
 *                      that are combined to form the target scan desired.                     *
 *                                                                                             *
 * OUTPUT:  Returns the target value of a suitable target. If no target was found then the     *
 *          value TARGET_NONE is returned.                                                     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/14/1994 JLB : Created.                                                                 *
 *   06/20/1995 JLB : Greatly optimized scan method.                                           *
 *=============================================================================================*/
TARGET TechnoClass::Greatest_Threat(ThreatType method) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("TARGET TechnoClass::Greatest_Threat(ThreatType method) const");
#endif
	ObjectClass const * bestobject = NULL;
	int bestval = -1;

	/*
	**	Build a quick elimination mask. If the RTTI of the object doesn't
	**	qualify with this mask, then we KNOW that it shouldn't be considered.
	*/
	int mask = 0;
	if (method & THREAT_CIVILIANS) mask |= ((1 << RTTI_BUILDING) | (1 << RTTI_INFANTRY) | (1 << RTTI_UNIT));
	if (method & THREAT_AIR) mask |= (1 << RTTI_AIRCRAFT);
	if (method & THREAT_CAPTURE) mask |= (1 << RTTI_BUILDING);
	if (method & THREAT_BUILDINGS) mask |= (1 << RTTI_BUILDING);
	if (method & THREAT_INFANTRY) mask |= (1 << RTTI_INFANTRY);
	if (method & THREAT_VEHICLES) mask |= (1 << RTTI_UNIT);

	/*
	**	Limit area target scans use a method where the actual map cells are
	**	examined for occupants. The occupant is then examined in turn. The
	**	best target within the area is returned as a target.
	*/
	if (method & (THREAT_AREA|THREAT_RANGE)) {
		int range = Threat_Range((method & THREAT_RANGE) ? 0 : 1);

//		int range = MAX(Weapon_Range(0), Weapon_Range(1));
//		if (!(method & THREAT_RANGE)) range *= 2;
//		range = Bound(range, 0x0100, 0x1400);			// Limit maximum scan distance.
		/* Cell range */
		int crange;
		if (range == 0) {
			crange = MAX(Weapon_Range(0, true), Weapon_Range(1, true)) / ICON_LEPTON_W;
			// Nyerguds's C&C Patch Project v1.04: Increase scan range when scanning for buildings.
			// Maximum added scan range for 3x3 or 2x4 buildings is 1.5 cells, so add 2.
			// The distance to the object will still be checked against 'range' anyway.
			// This is pointless for the THREAT_AREA method since it is not advanced
			// enough to add the extra range for structures.
			if (method & THREAT_BUILDINGS) {
				crange += 2;
			}
		} else {
			crange = range / ICON_LEPTON_W;
		}
		// Nyerguds's C&C Patch Project v1.04: Scan from center to fix bias towards facing.
//		CELL cell = Coord_Cell(Fire_Coord(0));
		CELL cell = Coord_Cell(Center_Coord());

		/*
		**	If aircraft are a legal target, then scan through all of them at this time.
		**	Scanning by cell is not possible for aircraft since they are not recorded
		**	at the cell level.
		*/
		if (method & THREAT_AIR) {
			for (int index = 0; index < Aircraft.Count(); index++) {
				TechnoClass * object = Aircraft.Ptr(index);

				int value = 0;
				if (Evaluate_Object(method, mask, range, object, value)) {
					if (value > bestval) {
						bestobject = object;
						bestval = value;
					}
				}
			}
		}

		/*
		**	When scanning the ground, always consider landed aircraft as a valid
		**	potential target. This is only true if vehicles are considered a
		**	valid target. A landed aircraft is considered a vehicle.
		*/
		if (method & THREAT_VEHICLES) {
			mask |= (1 << RTTI_AIRCRAFT);
		}

		// Nyerguds's C&C Patch Project v1.04: Fixed "best target" logic.

		/*
		**	Radiate outward from the object's location, looking for the best
		**	target.
		*/
		//TechnoClass const * object;
		//int value;
		for (int radius = 1; radius < crange; radius++) {

			/*
			**	Scan the top and bottom rows of the "box".
			*/
			for (int x = -radius; x <= radius; x++) {
				CELL newcell;

				if ((Cell_X(cell) + x) < Map.MapCellX) continue;
				if ((Cell_X(cell) + x) >= (Map.MapCellX+Map.MapCellWidth)) continue;

				if ((Cell_Y(cell) - radius) >= Map.MapCellY) {
					newcell = XY_Cell(Cell_X(cell) + x, Cell_Y(cell)-radius);
					Update_Best_Object(method, mask, newcell, range, &bestobject, bestval);
				}

				if ((Cell_Y(cell) + radius) < (Map.MapCellY+Map.MapCellHeight)) {
					newcell = XY_Cell(Cell_X(cell)+x, Cell_Y(cell)+radius);
					Update_Best_Object(method, mask, newcell, range, &bestobject, bestval);
				}
			}

			/*
			**	Scan the left and right columns of the "box".
			*/
			for (int y = -(radius-1); y < radius; y++) {
				CELL newcell;

				if ((Cell_Y(cell) + y) < Map.MapCellY) continue;
				if ((Cell_Y(cell) + y) >= (Map.MapCellY+Map.MapCellHeight)) continue;

				if ((Cell_X(cell) - radius) >= Map.MapCellX) {
					newcell = XY_Cell(Cell_X(cell)-radius, Cell_Y(cell)+y);
					Update_Best_Object(method, mask, newcell, range, &bestobject, bestval);
				}

				if ((Cell_X(cell) + radius) < (Map.MapCellX+Map.MapCellWidth)) {
					newcell = XY_Cell(Cell_X(cell)+radius, Cell_Y(cell)+y);
					Update_Best_Object(method, mask, newcell, range, &bestobject, bestval);
				}
			}

			// Nyerguds's C&C Patch Project v1.04: Removed early bailout on target scan.
			// Removed this, because it invalidates the distance modifier in Evaluate_Object.
#ifdef NYERPATCH_OBSOLETE
			/*
			**	Bail early if a target has already been found and the range is at
			**	one of the breaking points (i.e., normal range or range * 2).
			*/
			if (bestobject) {
				if (radius == crange/4) {
					return(bestobject->As_Target());
				}
				if (radius == crange/2) {
					return(bestobject->As_Target());
				}
			}
#endif
		}

	} else {

		/*
		**	A full map scan was requested. First scan through aircraft. The top map layer
		**	is NOT scanned since that layer will probably contain more bullets and animations
		**	than aircraft.
		*/
		int index;
		if (method & THREAT_AIR) {
			for (index = 0; index < Aircraft.Count(); index++) {
				TechnoClass * object = Aircraft.Ptr(index);

				int value = 0;
				if (Evaluate_Object(method, mask, -1, object, value)) {
					if (value > bestval) {
						bestobject = object;
						bestval = value;
					}
				}
			}
		}

		/*
		**	Now scan through the entire ground layer. This is painful, but what other
		**	choice is there?
		*/
		for (index = 0; index < Map.Layer[LAYER_GROUND].Count(); index++) {
			ObjectClass const * object = Map.Layer[LAYER_GROUND][index];

			int value = 0;
			if (object->Is_Techno() && Evaluate_Object(method, mask, -1, (TechnoClass const *)object, value)) {
				if (value > bestval) {
					bestobject = object;
					bestval = value;
				}
			}
		}
	}

	/*
	**	If a good target object was found, then return with the target value
	**	of it.
	*/
	if (bestobject) {
		return(bestobject->As_Target());
	}
	return(TARGET_NONE);
}


/***********************************************************************************************
 * TechnoClass::Owner -- Who is the owner of this object?                                      *
 *                                                                                             *
 *    Use this routine to examine this object and return who the owner is.                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the house number of the owner of this object.                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/09/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
HousesType TechnoClass::Owner(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("HousesType TechnoClass::Owner(void) const");
#endif
	return(House ? House->Class->House : HOUSE_NONE);
}


/***********************************************************************************************
 * TechnoClass::Clicked_As_Target -- Sets the flash count for this techno object.              *
 *                                                                                             *
 *    Use this routine to set the flash count for the object. This flash count is the number   *
 *    of times the object will "flash". Typically it is called as a result of the player       *
 *    clicking on this object in order to make it the target of a move or attack.              *
 *                                                                                             *
 * INPUT:   count -- The number of times the object should flash.                              *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/09/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Clicked_As_Target(int count)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Clicked_As_Target(int count)");
#endif
	FlashCount = count;
}


/***********************************************************************************************
 * TechnoClass::AI -- Handles AI processing for techno object.                                 *
 *                                                                                             *
 *    This routine handles AI processing for techno objects. Typically, this merely dispatches *
 *    to the appropriate AI routines for the base classes.                                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Make sure that this routine is only called ONCE per game tick.                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/09/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::AI(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::AI(void)");
#endif
	// Nyerguds's C&C Patch Project v1.04 Recoil state migrated to TechnoClass.
	/*
	**	Handle recoil recovery here.
	*/
	if (IsInRecoilState) {
		IsInRecoilState = false;
		Mark(MARK_CHANGE_REDRAW);
	}

	CargoClass::AI();
	RadioClass::AI();
	DoorClass::AI();

	/*
	** Handle decision to re-cloak here. Process the cloaking/decloaking operation.
	*/
	if (IsCloakable) {

		/*
		**	If this object is uncloaked, but it can be cloaked and it thinks that it
		**	is a good time do so, then begin cloaking.
		*/
		if (Cloak == UNCLOAKED) {
			if (IsOwnedByPlayer) Mark(MARK_CHANGE);
			CloakingDevice.Graphic_Logic();
			if (!Arm && CloakingDevice.Fetch_Stage()) {
				if (Health_Ratio() > 0x0040) {
					Do_Cloak();
					// Refreshing build placement is already done by Do_Cloak.
				} else {
					if (Random_Pick(0, 25) == 1) {
						Do_Cloak();
						// Refreshing build placement is already done by Do_Cloak.
					}
				}
			}
		} else {

			CloakType oldcloak = Cloak;
			VisualType pre = Visual_Character(true);
			CloakingDevice.Graphic_Logic();
			switch (Cloak) {

				/*
				**	Handle the uncloaking process. Always mark to redraw
				**	the object and when cloaking is complete, stabilize into
				**	the normal uncloaked state.
				*/
				case UNCLOAKING:
					Mark(MARK_CHANGE);
					if (Visual_Character(true) == VISUAL_NORMAL) {
						CloakingDevice.Set_Rate(UNCLOAK_VIS_TIME);
						CloakingDevice.Set_Stage(0);	// re-start the stage counter
						Cloak = UNCLOAKED;
					}
					break;

				/*
				**	Handle the cloaking process. Always mark to redraw the object
				**	and when the cloaking process is complete, stabilize into the
				**	normal cloaked state.
				*/
				case CLOAKING:
					Mark(MARK_CHANGE);
					switch (Visual_Character(true)) {

						/*
						**	If badly damaged, then it can never fully cloak.
						*/
						case VISUAL_DARKEN:
							if (Health_Ratio() < 0x0040 && Random_Pick(1, 3) == 1) {
								Cloak = UNCLOAKING;
							}
							break;

#ifdef NEVER
						case VISUAL_SHADOWY:
							if (pre != Visual_Character(true)) {
								Detach_All(false);
							}
							break;
#endif

						case VISUAL_HIDDEN:
							Cloak = CLOAKED;
							CloakingDevice.Set_Rate(0);

							/*
							**	Special check to ensure that if the unit is carring a captured
							**	flag, it will never fully cloak.
							*/
							if (What_Am_I() == RTTI_UNIT && ((UnitClass *)this)->Flagged != HOUSE_NONE) {
								Do_Shimmer();
							} else {
								Detach_All(false);
							}

							/*
							**	A computer controlled unit will try to scatter if possible so
							**	that it will be much harder to locate.
							*/
							if (What_Am_I() == RTTI_UNIT && !House->IsHuman) {
								Scatter(0, true);
							}
							break;
					}
					break;

				/*
				**	A cloaked object will always be redrawn if it is owned by the
				**	player. This ensures that the shimmering effect will animate.
				*/
				case CLOAKED:
					if (IsOwnedByPlayer) {
						Mark(MARK_CHANGE);
					}
					break;
			}
			if (oldcloak != Cloak) {
				// Nyerguds's C&C Patch Project v1.04: Recheck placement check on cloak change.
				Map.Recheck_Placement();
			}
		}
	}

	// Nyerguds's C&C Patch Project v1.04: Rocket Launcher popup logic.
	/*
	**	Handle active state; if it changes, flag the unit to redraw.
	**	A unit can go to active state instantly, but after losing a
	**	target, it will remain in active state for a while longer.
	*/
	TechnoTypeClass const * tt = Techno_Type_Class();
	if (tt->IsActiveTargeter) {
		bool wasActive = ActiveDetection > 0;
		if (Target_Legal(TarCom) &&
				((tt->Primary != WEAPON_NONE && In_Range(TarCom, 0)) ||
				(tt->Secondary != WEAPON_NONE && In_Range(TarCom, 1)))) {
			// Refresh active status to maximum reload delay.
			ActiveDetection = Rearm_Delay(true);
		} else if (wasActive) {
			// Fade out
			ActiveDetection--;
		}
		bool isActive = ActiveDetection > 0;
		if (isActive != wasActive) {
			Mark(MARK_CHANGE_REDRAW);
		}
	}

	/*
	**	Arming delay always counts down to zero.
	*/
	if (Arm) Arm--;

	/*
	**	Update the animation timer system. If the animation stage
	**	changes, then flag the object to be redrawn as well as  determine
	**	if the current animation process needs to change.
	*/
	if (What_Am_I() != RTTI_BUILDING) {
		if (StageClass::Graphic_Logic() || Time_To_Redraw()) {
			Mark(MARK_CHANGE);
		}
	}

	/*
	**	If the object is flashing and a change of flash state has occured, then mark the
	**	object to be redrawn.
	*/
	if (FlasherClass::Process()) {
		Mark(MARK_CHANGE);
	}
}


/***********************************************************************************************
 * TechnoClass::Select -- Selects object and checks to see if can be selected.                 *
 *                                                                                             *
 *    This function checks to see if this techno object can be selected. If it can, then it    *
 *    is selected.                                                                             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/11/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Select(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Select(void)");
#endif
	if (!IsDiscoveredByPlayer && !IsOwnedByPlayer && !Debug_Unshroud) {
		return(false);
	}

	if (RadioClass::Select()) {

		/*
		**	Speak a confirmation of selection.
		*/
		if (IsOwnedByPlayer && AllowVoice) {
			Response_Select();
		}
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * TechnoClass::Can_Fire -- Determines if this techno object can fire.                         *
 *                                                                                             *
 *    This performs a simple check to make sure that this techno object can fire. At this      *
 *    level, the only thing checked for is the rearming delay.                                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the fire legality control code.                                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/23/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
FireErrorType TechnoClass::Can_Fire(TARGET target, int which) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("FireErrorType TechnoClass::Can_Fire(TARGET target, int which) const");
#endif
	/*
	**	Don't allow firing if the target is illegal.
	*/
	if (!Target_Legal(target)) {
		return(FIRE_ILLEGAL);
	}

	ObjectClass * object = As_Object(target);

	/*
	**	If the object is completely cloaked, then you can't fire on it.
	*/
//Mono_Printf("Units[0]=%p.\n", Units.Raw_Ptr(0));
//Mono_Printf("Infantry[0]=%p.\n", Infantry.Raw_Ptr(0));
//Mono_Printf("Buildings[0]=%p.\n", Buildings.Raw_Ptr(0));
//Mono_Printf("Aircraft[0]=%p.\n", Aircraft.Raw_Ptr(0));
//Mono_Printf("object=%p, Strength=%d, IsActive=%d, IsInLimbo=%d.\n", object, (long)object->Strength, object->IsActive, object->IsInLimbo);Get_Key();
	if (object && /*(object->IsActive || GameToPlay != GAME_NORMAL) &&*/ object->Is_Techno() && ((TechnoClass *)object)->Cloak == CLOAKED) {
		return(FIRE_CANT);
	}

	/*
	**	If there is no weapon, then firing is not allowed.
	*/
	WeaponType weap = (which == 0) ? Techno_Type_Class()->Primary : Techno_Type_Class()->Secondary;
	if (weap == WEAPON_NONE) {
		return(FIRE_CANT);
	}

	/*
	**	Can only fire anti-aircraft weapons against aircraft unless the aircraft is
	**	sitting on the ground.
	*/
	if (object && object->What_Am_I() == RTTI_AIRCRAFT &&
			!BulletTypeClass::As_Reference(Weapons[weap].Fires).IsAntiAircraft &&
			((AircraftClass *)object)->Altitude > 0) {

		return(FIRE_CANT);
	}

	/*
	**	Don't allow firing if still rearming.
	*/
	if (Arm) return(FIRE_REARM);

	/*
	**	The target must be within range in order to allow firing.
	*/
	if (!In_Range(target, which)) {
		return(FIRE_RANGE);
	}

	/*
	**	If there is no ammo left, then it can't fire.
	*/
	if (!Ammo) {
		return(FIRE_AMMO);
	}

	/*
	**	If cloaked, then firing is disabled.
	*/
	if (Cloak != UNCLOAKED) {
		return(FIRE_CLOAKED);
	}

	return(FIRE_OK);
}


/***********************************************************************************************
 * TechnoClass::Stun -- Prepares the object for removal from the game.                         *
 *                                                                                             *
 *    This routine handles cleaning up this techno object from the game system so that when    *
 *    it is subsequently removed, it doesn't leave any loose ends.                             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/23/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Stun(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Stun(void)");
#endif
	Assign_Target(TARGET_NONE);
	Assign_Destination(TARGET_NONE);
	Transmit_Message(RADIO_OVER_OUT);
	Detach_All();
	Unselect();
}


/***********************************************************************************************
 * TechnoClass::Assign_Target -- Assigns the targeting computer with specified target.         *
 *                                                                                             *
 *    Use this routine to set the targeting computer for this object. It checks to make sure   *
 *    that targeting of itself is prohibited.                                                  *
 *                                                                                             *
 * INPUT:   target   -- The target for this object to attack.                                  *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/23/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Assign_Target(TARGET target)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Assign_Target(TARGET target)");
#endif
	if (target == TarCom) return;

	if (!Target_Legal(target)) {
		target = TARGET_NONE;
	} else {

		/*
		**	Prevent targeting of self.
		*/
		if (target == As_Target()) {
			target = ::As_Target(Coord_Cell(Coord));
		} else {

			/*
			**	Make sure that the target is not already dead.
			*/
			ObjectClass * object = As_Object(target);
			if (object && (object->IsActive == false || object->Strength == 0)) {
				target = TARGET_NONE;
			}
		}
	}

	/*
	**	Set the unit's targeting computer.
	*/
	TarCom = target;
}


/***********************************************************************************************
 * TechnoClass::Rearm_Delay -- Calculates the delay before firing can occur.                   *
 *                                                                                             *
 *    This function calculates the delay between shots. It determines this from the standard   *
 *    rate of fire (ROF) of the base class and modifies it according to game speed and         *
 *    whether this is the first or second shot. All single shot attackers consider their       *
 *    shots to be "second" since the second shot is the one handled normally. The first shot   *
 *    usually gets assigned a much shorter delay time before the next shot can fire.           *
 *                                                                                             *
 * INPUT:   second   -- bool; Is this the second of a two shot salvo?                          *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before the next shot may fire.     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/26/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoClass::Rearm_Delay(bool second) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoClass::Rearm_Delay(bool second) const");
#endif
	if (second) {
		return(Weapons[Techno_Type_Class()->Primary].ROF + 3);
	}
	return(9);
}


/***********************************************************************************************
 * TechnoClass::Fire_At -- Fires projectile at target specified.                               *
 *                                                                                             *
 *    This is the main projectile firing code. Buildings, units, and infantry route fire       *
 *    requests through this function.                                                          *
 *                                                                                             *
 * INPUT:   target   -- The target that the projectile is to be fired at.                      *
 *                                                                                             *
 *          which    -- Which weapon to fire.                                                  *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the projectile object that was fired. If no projectile   *
 *          could be created or there was some other illegality detected, the return value     *
 *          will be NULL.                                                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/26/1994 JLB : Created.                                                                 *
 *   07/03/1995 JLB : Moving platforms fire inaccurate projectiles.                            *
 *=============================================================================================*/
BulletClass * TechnoClass::Fire_At(TARGET target, int which)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("BulletClass * TechnoClass::Fire_At(TARGET target, int which)");
#endif
	BulletClass		*bullet;				// Projectile.
	DirType			dir;					// The facing to impart upon the projectile.
	COORDINATE				target_coord;		// Coordinate of the target.
	COORDINATE				fire_coord;			// Coordinate of firing position.
	TechnoTypeClass const & tclass = *Techno_Type_Class();
	ObjectClass		*object;

	// Nyerguds's C&C Patch Project v1.04: Block Fire_At if techno is unarmed.
	// [from Remaster] Completely block this logic if techno is unarmed.
	if ((which == 0 && tclass.Primary == WEAPON_NONE) || (which == 1 && tclass.Secondary == WEAPON_NONE)) {
		return(NULL);
	}

	WeaponTypeClass const *weapon = (which == 0) ? &Weapons[tclass.Primary] : &Weapons[tclass.Secondary];
	BulletTypeClass const &btype = BulletTypeClass::As_Reference(weapon->Fires);

	/*
	**	Perform a quick legality check to see if firing can occur.
	*/
	if (Debug_Map || weapon->Fires == BULLET_NONE || !Target_Legal(target)) {
		return(NULL);
	}

	/*
	**	Fetch the target coordinate for the target specified.
	*/
	object = As_Object(target);
	if (object) {
		target_coord = object->Target_Coord();
	} else {
		target_coord = As_Coord(target);
	}

	/*
	**	Get the location where the projectile should appear.
	*/
	fire_coord = Fire_Coord(which);

	/*
	**	If the projectile is a homing type (such as a missile), then it will
	**	launch in the direction the turret is facing, NOT necessarily the same
	**	direction as the target.
	*/
	if (btype.IsHoming || btype.IsDropping) {
		dir = Fire_Direction();
		if (btype.IsDropping) {
			fire_coord = Center_Coord();
		}
	} else {
		dir = ::Direction(fire_coord, target_coord);
	}

	/*
	**	Create the projectile. Then process any special operations that
	**	need to be performed according to the style of projectile
	**	created.
	*/
 	bullet = new BulletClass(weapon->Fires);
	if (bullet) {
		bullet->Assign_Target(target);
		bullet->Set_Payback(this);
		bullet->Strength = weapon->Attack;
		/*
		**	Nyerguds's C&C Patch Project v1.04: Fix grenade range vs buildings falling short.
		**	Add actual range as max scatter range, to fix attacks against buildings falling short.
		**	The real origin is also given, to avoid more South Advantage nonsense.
		*/
		bullet->RealOrigin = Coord;
		bullet->MaxScatterRange = Weapon_Range(which, true, target);

		/*
		**	If this is firing from a moving platform, then the projectile is inaccurate.
		*/
		if (Special.IsDefenderAdvantage && What_Am_I() != RTTI_BUILDING && ((FootClass const *)this)->IsDriving) {
			bullet->IsInaccurate = true;
		}

		if (bullet->Unlimbo(fire_coord, dir)) {
//Mono_Printf("Units[0]=%p.\n", Units.Raw_Ptr(0));
//Mono_Printf("Infantry[0]=%p.\n", Infantry.Raw_Ptr(0));
//Mono_Printf("Buildings[0]=%p.\n", Buildings.Raw_Ptr(0));
//Mono_Printf("Aircraft[0]=%p.\n", Aircraft.Raw_Ptr(0));
//Mono_Printf("object=%p, Strength=%d, IsActive=%d, IsInLimbo=%d.\n", object, (long)object->Strength, object->IsActive, object->IsInLimbo);Get_Key();
			bullet->Set_Payback(this);
			bullet->Strength = weapon->Attack;
			// Nyerguds's C&C Patch Project v1.04: Added specific recoil properties to bullets.
			const BulletTypeClass * bclass = bullet->Class;
			if (bclass->IsKicker) {
				IsInRecoilState = tclass.IsTurretEquipped || bclass->IsBodyKicker;
				Mark(MARK_CHANGE_REDRAW);
			}
		} else {
			delete bullet;
		}
		Arm = Rearm_Delay(IsSecondShot);
		if (tclass.IsTwoShooter) {
			IsSecondShot = (IsSecondShot == false);
		}

		/*
		**	If there is a special firing animation, then create and attach it
		**	now.
		*/
		// Nyerguds's C&C Patch Project v1.04: Buildings take care of the animation themselves.
		if (weapon->Anim != ANIM_NONE && this->What_Am_I() != RTTI_BUILDING) {
			AnimType anim = weapon->Anim;
			// Nyerguds's C&C Patch Project v1.04: Made directional animations a specific type.
			// Normally this should always have the north-facing one set, but if not, it does compensate.
			FacingType facing = AnimTypeClass::As_Reference(anim).Facing;
			if (facing != FACING_NONE) {
				anim = (AnimType)(anim + (int)Dir_Facing(Fire_Direction()) - (int)facing);
			}
			// Nyerguds's C&C Patch Project v1.04: Fix double barrel units showing flash on wrong barrel.
			// Don't call Fire_Coord() again; IsSecondShot has potentially changed. Use cached coords.
			AnimClass * flash = new AnimClass(anim, fire_coord);
			if (flash) {
				flash->Attach_To(this);
				// If fire spreads from this animation, this unit will be blamed for it.
				flash->Set_Payback(this);
			}
		}

		/*
		**	Reduce ammunition for this object.
		*/
		if (Ammo > 0) {
			Ammo--;
		}

		// Nyerguds's C&C Patch Project v1.04: Always reset "IsSecondShot" if ammo ran out.
		if (!Ammo && tclass.IsTwoShooter) {
			IsSecondShot = false;
			Arm = Rearm_Delay(false);
		}

		// Nyerguds's C&C Patch Project v1.04: Draw the laser beam in TechnoClass.
		if (weapon->Fires == BULLET_LASER) {
			Draw_Laser(target, which);
			new SmudgeClass(Random_Pick(SMUDGE_SCORCH1, SMUDGE_SCORCH6), As_Coord(target) );
		}

		/*
		**	Firing will in all likelihood, require the unit to be redraw. Flag it to be
		**	redrawn here.
		*/
		Mark(MARK_CHANGE);

		/*
		**	If a projectile was fired from a unit that is hidden in the darkness,
		**	reveal that unit and a little area around it.
		** For multiplayer games, only reveal the unit if the target is the
		** local player.
		*/
		if ((!IsOwnedByPlayer && !IsDiscoveredByPlayer) || !Map[Coord_Cell(Center_Coord())].IsMapped) {
			if (GameToPlay == GAME_NORMAL) {
				Map.Sight_From(Coord_Cell(Center_Coord()), 1, false);
			} else {
				ObjectClass *obj = As_Object(target);
				if (obj) {
					HousesType tgt_owner = obj->Owner();

					if (PlayerPtr->Class->House == tgt_owner) {
						Map.Sight_From(Coord_Cell(Center_Coord()), 1, false);
					}
				}
			}
		}
	}

	return(bullet);
}


/***********************************************************************************************
 * TechnoClass::Draw_Laser -- draws the laser beam                                             *
 *                                                                                             *
 *    This routine is called for calling the special laser beam effect when a laser            *
 *    weapon is fired.                                                                         *
 *                                                                                             *
 * INPUT:   target   -- The target to fire upon.                                               *
 *                                                                                             *
 *          which    -- Which weapon is the laser that is firing. 0=primary, 1=secondary.      *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/01/2025 MM : Migrated from BuildingClass::Fire_At, added directional offsets           *
 *=============================================================================================*/
void TechnoClass::Draw_Laser(TARGET target, int which) {
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Draw_Laser(TARGET target, int which)");
#endif
	//                                             N   NE  E   SE  S   SW  W   NW
	static const char _nudge_x1a[FACING_COUNT] = { -1, -1,  0,  0,  1,  1,  0,  0};
	static const char _nudge_y1a[FACING_COUNT] = {  0,  0, -1, -1,  0,  0,  1,  1};
	static const char _nudge_x1b[FACING_COUNT] = {  1,  0,  0, -1, -1,  0,  0,  1};
	static const char _nudge_y1b[FACING_COUNT] = {  0,  1,  1,  0,  0, -1, -1,  0};

	COORDINATE source, dest;
	source = Fire_Coord(which);
	dest = As_Coord(target);
	if (Map.Push_Onto_TacMap(source, dest) && SpecialDialog == SDLG_NONE) {
		int x1,y1,x1a,y1a,x1b,y1b,x2,y2;
		Map.Coord_To_Pixel(source, x1, y1);
		Map.Coord_To_Pixel(dest, x2, y2);
		x1 += Map.TacPixelX;
		y1 += Map.TacPixelY;
		x2 += Map.TacPixelX;
		y2 += Map.TacPixelY;
		x1a = x1b = x1;
		y1a = y1b = y1;
		// Spread out the beam according to the direction of the target so it always looks nice.
		FacingType facing = Facing_To_8((DirType)Desired_Facing8(x1, y1, x2, y2));
		x1a += _nudge_x1a[facing];
		y1a += _nudge_y1a[facing];
		x1b += _nudge_x1b[facing];
		y1b += _nudge_y1b[facing];
		Set_Logic_Page(SeenBuff);
		// Should technically check if the extra lines are inside TacMap too...
		LogicPage->Draw_Line(x1a, y1a, x2, y2, 0x7D);
		LogicPage->Draw_Line(x1b, y1b, x2, y2, 0x7D);
		LogicPage->Draw_Line(x1, y1, x2, y2, 0x7F);
		Delay(1);	// Make sure line is visible briefly
		Map.Flag_To_Redraw(true);
	}
}


/***********************************************************************************************
 * TechnoClass::Player_Assign_Mission -- Assigns a mission as result of player input.          *
 *                                                                                             *
 *    This routine is called when the mission for an object needs to change as a result of     *
 *    player input. The basic operation would be to queue the event and let the action         *
 *    occur at the frame dictated by the queing system. However, if a voice response is        *
 *    indicated, then perform it at this time. This will give a greater illusion of            *
 *    immediate response.                                                                      *
 *                                                                                             *
 * INPUT:   order       -- The mission order to assign to this object.                         *
 *                                                                                             *
 *          target      -- The target of this object. This will be used for combat and attack. *
 *                                                                                             *
 *          destination -- The movement destination for this object.                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/22/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Player_Assign_Mission(MissionType mission, TARGET target, TARGET destination)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Player_Assign_Mission(MissionType mission, TARGET target, TARGET destination)");
#endif
	if (AllowVoice) {
		switch(mission)
		{
			// Nyerguds's TUC Quick Fix Patch v1.02: commando-voice
			case MISSION_SABOTAGE:
				Response_Sabotage();
				break;
			// Nyerguds's C&C Patch Project v1.04: Area Guard and Stop use Response_Attack().
			// Don't use Response_Move: hearing "moving out!" is weird when it makes them stop.
			case MISSION_ATTACK:
			case MISSION_GUARD_AREA:
			case MISSION_GUARD:
			case MISSION_STOP:
				Response_Attack();
				break;
			default:
				Response_Move();
				break;
		}
	}
	// Used when "S" is pressed, but should execute full Enter_Idle_Mode routine.
	if (mission == MISSION_STOP || mission == MISSION_GUARD) {
		// Idle is a special event. Need to queue it directly.
		OutList.Add(EventClass(EventClass::IDLE, As_Target()));
	} else {
		Queue_Mission(As_Target(), mission, target, destination);
	}
}


/***********************************************************************************************
 * TechnoClass::What_Action -- Determines what action to perform if object is selected.        *
 *                                                                                             *
 *    This routine will examine the object specified and return with the action that will      *
 *    be performed if the mouse button were clicked over the object.                           *
 *                                                                                             *
 * INPUT:   object   -- The object that the mouse button might be clicked on.                  *
 *                                                                                             *
 * OUTPUT:  Returns with the action that will be performed if the object was clicked on.       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *   03/21/1995 JLB : Special target control for trees.                                        *
 *=============================================================================================*/
ActionType TechnoClass::What_Action(ObjectClass * object) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ActionType TechnoClass::What_Action(ObjectClass * object) const");
#endif
	if (object) {

		/*
		**	Return the ACTION_SELF flag if clicking on itself. However, if this
		**	object cannot do anything special with itself, then just return with
		**	the no action flag.
		*/
 		// Nyerguds's C&C Patch Project v1.04: Don't restrict Deploy action to 1-unit selection.
		// Don't disallow deploy just because more is selected. This is now checked afterwards.
		if (object == this && /*CurrentObject.Count() == 1 &&*/ IsOwnedByPlayer) {
			return(ACTION_SELF);
		}

		bool altdown = (Keyboard::Down(KN_LALT) || Keyboard::Down(KN_RALT));
		bool ctrldown = (Keyboard::Down(KN_LCTRL) || Keyboard::Down(KN_RCTRL));
		bool shiftdown = (Keyboard::Down(KN_LSHIFT) || Keyboard::Down(KN_RSHIFT));

		// Nyerguds's TUC Quick Fix Patch v1.03: aircraft-no-area-guard
		if (What_Am_I() == RTTI_AIRCRAFT && ctrldown && altdown) {
			return ACTION_SELECT;
		}

		/*
		**	Special guard area mission is possible if both the control and the
		**	alt keys are held down.
		*/
		if (IsOwnedByPlayer && ctrldown && altdown && Can_Player_Move() && Can_Player_Fire()) {
			return(ACTION_GUARD_AREA);
		}

		/*
		**	Special override to force a move regardless of what is occupying the location.
		*/
		if (altdown) {
			if (IsOwnedByPlayer && Can_Player_Move()) {
				return(ACTION_MOVE);
			}
		}

		/*
		**	Override so that toggled select state can be performed while the <SHIFT> key
		**	is held down.
		*/
		if (shiftdown) {
			if (IsOwnedByPlayer && !IsALoaner) {
				return(ACTION_TOGGLE_SELECT);
			}
		}

		/*
		**	If firing is possible and legal, then return this action potential.
		*/
		// Nyerguds's C&C Patch Project v1.04: Block TreeTarget from targeting indestructible trees.
		if (IsOwnedByPlayer
			&& (ctrldown || !House->Is_Ally(object))
			&& (ctrldown || object->Class_Of().IsLegalTarget || (Special.IsTreeTarget && object->What_Am_I() == RTTI_TERRAIN && !object->Class_Of().IsImmune))) {
			// Nyerguds's C&C Patch Project v1.04: Show different cursor for targets in range.
			bool inrange = In_Range(object, 0);
			if (Can_Player_Move() || inrange) {
				return((inrange && !Options.NoRangeIndicator) ? ACTION_ATTACK_NOW : ACTION_ATTACK);
			}
		}

		/*
		**	Possibly try to select the specified object, if that is warranted.
		*/
		if (!Is_Weapon_Equipped() || !IsOwnedByPlayer || object->Owner() == Owner()) {
			if ((!IsALoaner || !IsOwnedByPlayer) && object->Class_Of().IsSelectable && !object->IsSelected) {
				return(ACTION_SELECT);
			}
			return(ACTION_NONE);
		}
	}
	return(ACTION_NONE);
}


/***********************************************************************************************
 * TechnoClass::What_Action -- Determines action to perform if cell is clicked on.             *
 *                                                                                             *
 *    Use this routine to determine what action will be performed if the specified cell        *
 *    is clicked on. Usually this action is either a ACTION_MOVE or ACTION_NOMOVE. The action  *
 *    nomove is used to perform special case checking for nearby cells if in fact the mouse    *
 *    is clicked over the cell.                                                                *
 *                                                                                             *
 * INPUT:   cell  -- The cell to check for being clicked over.                                 *
 *                                                                                             *
 * OUTPUT:  Returns with the action that will occur if the cell is clicked on.                 *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *   07/10/1995 JLB : Force fire for buildings is explicitely disabled.                        *
 *=============================================================================================*/
ActionType TechnoClass::What_Action(CELL cell) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ActionType TechnoClass::What_Action(CELL cell) const");
#endif
	CellClass const * cellptr = &Map[cell];
	OverlayTypeClass const * optr = NULL;

	bool ctrldown = Keyboard::Down(KN_LCTRL) || Keyboard::Down(KN_RCTRL);
	bool shiftdown = Keyboard::Down(KN_LSHIFT) || Keyboard::Down(KN_RSHIFT);
	bool altdown = (Keyboard::Down(KN_LALT) || Keyboard::Down(KN_RALT));

	// Nyerguds's TUC Quick Fix Patch v1.03: aircraft-no-area-guard
	if (What_Am_I() == RTTI_AIRCRAFT && ctrldown && altdown) {
		return ACTION_NONE;
	}

	/*
	**	Disable recognizing the <CTRL> key forced fire option when dealing with buildings.
	*/
	if (What_Am_I() == RTTI_BUILDING) ctrldown = false;

	if (cellptr->Overlay != OVERLAY_NONE) {
		optr = &OverlayTypeClass::As_Reference(cellptr->Overlay);
	}

	/*
	**	Special guard area mission is possible if both the control and the
	**	alt keys are held down.
	*/
	// Nyerguds's C&C Patch Project v1.04: Allow Guard Area order on harvesters.
	if (IsOwnedByPlayer && ctrldown && altdown && Can_Player_Move() && (Can_Player_Fire() || (What_Am_I() == RTTI_UNIT && ((UnitClass *)this)->Class->IsToHarvest))) {
		return(ACTION_GUARD_AREA);
	}

	if (IsOwnedByPlayer && Techno_Type_Class()->Primary != WEAPON_NONE && (ctrldown || (optr && optr->IsLegalTarget))) {
		WarheadTypeClass const * whead = &Warheads[BulletTypeClass::As_Reference(Weapons[Techno_Type_Class()->Primary].Fires).Warhead];
		// Nyerguds's TUC Quick Fix Patch v1.02: overlay-force-fire
		// Allow force-fire on overlay.
		if (!optr || ctrldown || (optr->IsWall && (whead->IsWallDestroyer || (whead->IsWoodDestroyer && optr->IsWooden)))) {
			bool inrange = In_Range(::As_Target(cell), 0);
			if (Can_Player_Move() || inrange) {
				return((inrange && !Options.NoRangeIndicator) ? ACTION_ATTACK_NOW : ACTION_ATTACK);
			}
		}
	}

	if (IsOwnedByPlayer && Can_Player_Move()) {

		/*
		**	Special override to force a move regardless of what is occupying the location.
		*/
		if (shiftdown) {
			return(ACTION_MOVE);
		}

		/*
		**	If the object can enter the cell specified, then allow
		**	movement to it.
		*/
		if (Can_Enter_Cell(cell) <= MOVE_CLOAK) {
			return(ACTION_MOVE);
		}
		return(ACTION_NOMOVE);
	}
	return(ACTION_NONE);
}


/***********************************************************************************************
 * TechnoClass::Can_Player_Move -- Determines if the object can move be moved by player.       *
 *                                                                                             *
 *    Use this routine to determine whether a movement order can be given to this object.      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  bool; Can this object be given a movement order by the player?                     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Can_Player_Move(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Can_Player_Move(void) const");
#endif
	return(IsOwnedByPlayer);
}


/***********************************************************************************************
 * TechnoClass::Can_Player_Fire -- Determines if the player can give this object a fire order. *
 *                                                                                             *
 *    Call this routine to determine if this object can be given a fire order by the player.   *
 *    Such objects will affect the mouse cursor accordingly -- usually causes the targeting    *
 *    cursor to appear.                                                                        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  bool; Can this object be given firing orders by the player?                        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/23/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Can_Player_Fire(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Can_Player_Fire(void) const");
#endif
	if (House->IsHuman && Is_Techno() && Techno_Type_Class()->Primary != WEAPON_NONE) {
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * TechnoClass::Is_Weapon_Equipped -- Determines if this object has a combat weapon.          *
 *                                                                                             *
 *    Use this routine to determine if this object is equipped with a combat weapon. Such      *
 *    determination is used by the AI system to gauge the threat potential of the object.      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  bool; Is this object equipped with a combat weapon?                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/23/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Is_Weapon_Equipped(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Is_Weapon_Equipped(void) const");
#endif
	return(Techno_Type_Class()->Primary != WEAPON_NONE);
}


/***********************************************************************************************
 * TechnoClass::Can_Repair -- Determines if the object can and should be repaired.             *
 *                                                                                             *
 *    Use this routine to determine if the specified object is a candidate for repair. In      *
 *    order to qualify, the object must be allowed to be repaired (in theory) and it must      *
 *    be below full strength. If these conditions are met, then it can be repaired.            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  bool; May this unit be repaired? A return value of false may mean that the object  *
 *                is not allowed to be repaired, or it might be full strength already.         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/23/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Can_Repair(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Can_Repair(void) const");
#endif
	/*
	**	Temporary hack to disable repair cursor over non-buildings.
	*/
	if (What_Am_I() == RTTI_UNIT || What_Am_I() == RTTI_INFANTRY || What_Am_I() == RTTI_AIRCRAFT) {
		return(false);
	}
	return(Techno_Type_Class()->IsRepairable && Strength != Class_Of().MaxStrength);
}


/***********************************************************************************************
 * TechnoClass::Weapon_Range -- Determines the maximum range for the weapon.                   *
 *                                                                                             *
 *    Use this routine to determine the maximum range for the weapon indicated.                *
 *                                                                                             *
 * INPUT:   which -- Which weapon to use when determining the range. 0=primary, 1=secondary.   *
 *                                                                                             *
 *          withbarrel -- (Optional) Include the barrel length in the length value. Don't      *
 *                        enable this for calculations that use Fire_Coord(), since that       *
 *                        already includes the barrel length.                                  *
 *                                                                                             *
 *          target -- (Optional) Target to attack. If this is a building, the range will be    *
 *                    adjusted to account for the building dimensions.                         *
 *                                                                                             *
 * OUTPUT:  Returns with the range of the weapon (in leptons).                                 *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/19/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoClass::Weapon_Range(int which, bool withbarrel, TARGET target) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoClass::Weapon_Range(int which, bool withbarrel, TARGET target) const");
#endif
	WeaponType weapon = WEAPON_NONE;
	TechnoTypeClass const & ttype = *Techno_Type_Class();
	int barrel = 0;
	switch (which) {
		case 0:
			weapon = ttype.Primary;
			barrel = ttype.BarrelLengthPrimary;
			break;

		case 1:
			weapon = ttype.Secondary;
			barrel = ttype.BarrelLengthSecondary;
			break;
	}
	int range = withbarrel ? barrel : 0;
	if (weapon == WEAPON_NONE) {
		return(range);
	}
	if (weapon == WEAPON_NIKE && GameToPlay == GAME_NORMAL) {
		range += Weapons[weapon].Range*2;
	} else {
		range += Weapons[weapon].Range;
	}
	// Nyerguds's C&C Patch Project v1.04: Add extra range for buildings.
	// Refactored to centralize the logic in one function only.
	/*
	** If the object that we are attacking is a building, adjust the unit's
	** max range so that people can stand far away from the buildings and
	** hit them.
	*/
	if (target != TARGET_NONE) {
		BuildingClass * const bld = As_Building(target);
		if (bld) {
			BuildingTypeClass const * btype = bld->Class;
			range += ((btype->Width() + btype->Height()) * (ICON_LEPTON_W / 4));
		}
	}
	return(range);
}


/***************************************************************************
 * TechnoClass::Override_Mission -- temporarily overides a units mission   *
 *                                                                         *
 *                                                                         *
 *                                                                         *
 * INPUT:      MissionType mission - the mission we want to overide        *
 *               TARGET      tarcom  - the new target we want to overide   *
 *               TARGET      navcom  - the new navigation point to overide *
 *                                                                         *
 * OUTPUT:      none                                                       *
 *                                                                         *
 * WARNINGS:   If a mission is already overidden, the current mission is   *
 *               just re-assigned.                                         *
 *                                                                         *
 * HISTORY:                                                                *
 *   04/28/1995 PWG : Created.                                             *
 *=========================================================================*/
void TechnoClass::Override_Mission(MissionType mission, TARGET tarcom, TARGET navcom)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Override_Mission(MissionType mission, TARGET tarcom, TARGET navcom)");
#endif
	SuspendedTarCom = TarCom;
	RadioClass::Override_Mission(mission, tarcom, navcom);
	Assign_Target(tarcom);
}


/***************************************************************************
 * TechnoClass::Restore_Mission -- Restores an overidden mission           *
 *                                                                         *
 * INPUT:      none                                                        *
 *                                                                         *
 * OUTPUT:     none                                                        *
 *                                                                         *
 * WARNINGS:   none                                                        *
 *                                                                         *
 * HISTORY:                                                                *
 *   04/28/1995 PWG : Created.                                             *
 *=========================================================================*/
bool TechnoClass::Restore_Mission(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Restore_Mission(void)");
#endif
	if (RadioClass::Restore_Mission()) {
		Assign_Target(SuspendedTarCom);
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * TechnoClass::Captured -- Handles capturing this object.                                     *
 *                                                                                             *
 *    This routine is called when this object gets captured by the house specified. It handles *
 *    removing this object from any targeting computers and then changes the ownership of      *
 *    the object to the new house.                                                             *
 *                                                                                             *
 * INPUT:   newowner -- Pointer to the house that is now the new owner.                        *
 *                                                                                             *
 * OUTPUT:  Was the object captured? Failure would mean that it is already under control of    *
 *          the house specified.                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Captured(HouseClass * newowner)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Captured(HouseClass * newowner)");
#endif
	if (newowner && newowner != House) {

		/*
		**	Capture attempt springs any "entered" trigger. The entered trigger
		**	occurs first since there may be a special trigger attached to this
		**	object that flags a capture as a win and a destroy as a loss. This
		**	order is necessary because the object is recorded as a kill as well.
		*/
		if (Trigger /*&& Trigger->House == newowner->Class->House*/) {
			Trigger->Spring(EVENT_PLAYER_ENTERED, this);
		}

		/*
		**	Record this as a kill.
		*/
		// Nyerguds's C&C Patch Project v1.04: Let Record_The_Kill handle capture recording.
		// Record_The_Kill can now handle Houses without actual source.
		Record_The_Kill(NULL, *newowner);

#ifdef NYERPATCH_OBSOLETE
		/*
		**	Special kill record logic for capture process.
		*/
		switch (What_Am_I()) {
			case RTTI_BUILDING:
				if (newowner) newowner->BuildingsKilled[Owner()]++;
				break;

			case RTTI_AIRCRAFT:
			case RTTI_INFANTRY:
			case RTTI_UNIT:
				if (newowner) newowner->UnitsKilled[Owner()]++;
				break;

			default:
				break;
		}
#endif
		House->WhoLastHurtMe = newowner->Class->House;

		/*
		**	Remove from targeting computers.
		*/
		Detach_All(false);

#ifdef NEVER
		/*
		**	Break off any radio contact.
		*/
		Transmit_Message(RADIO_OVER_OUT);
#endif

		/*
		**	Change ownership now.
		*/
		House = newowner;
		IsOwnedByPlayer = (House == PlayerPtr);

		// Nyerguds's C&C Patch Project v1.04: Recheck placement check on capture.
		// Reset building placement proximity check since something has changed ownership.
		Map.Recheck_Placement();

		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * TechnoClass::Take_Damage -- Records damage assessed to this object.                         *
 *                                                                                             *
 *    This routine is called when this object has taken damage. It handles recording whether   *
 *    this object has been destroyed. If it has, then mark the appropriate kill records as     *
 *    necessary.                                                                               *
 *                                                                                             *
 * INPUT:   damage   -- Amount of damage to inflict.                                           *
 *                      This value will be adjusted to the actual taken damage.                *
 *                                                                                             *
 *          distance -- The distance from the damage center point to the object's center point.*
 *                                                                                             *
 *          warhead  -- The warhead type that the damage occurs from.                          *
 *                                                                                             *
 *          source   -- The source of the damage. This is used to change targeting.            *
 *                                                                                             *
 *          house    -- Source of the damage if no techno is available to blame.               *
 *                                                                                             *
 *          fromburn -- The damage is a result of an animation burning the object.             *
 *                                                                                             *
 * OUTPUT:  Returns the ResultType that indicates what the effect of the damage was.           *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/20/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
ResultType TechnoClass::Take_Damage(int & damage, int distance, WarheadType warhead, TechnoClass * source, HousesType house, bool fromburn)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ResultType TechnoClass::Take_Damage(int & damage, int distance, WarheadType warhead, TechnoClass * source, HousesType house, bool fromburn)");
#endif
	ResultType result = ObjectClass::Take_Damage(damage, distance, warhead, source, house, fromburn);

	switch (result) {
		case RESULT_DESTROYED:
			Transmit_Message(RADIO_OVER_OUT);
			Stun();
			break;

		/*
		**	If some damage was received and this object is cloaked, shimmer
		**	the cloak a bit.
		*/
		default:
			if (source && !House->Is_Ally(source)) {
				IsTickedOff = true;
			}
			Do_Shimmer();
			break;

		case RESULT_NONE:
			break;
	}
	return(result);
}


/***********************************************************************************************
 * TechnoTypeClass::Max_Passengers -- Fetches the maximum passengers allowed.                  *
 *                                                                                             *
 *    This routine will return with the maximum number of passengers allowed in this           *
 *    transport. This typically applies to APCs and possibley transport helicopters.           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of passengers this transport can carry.                    *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/20/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoTypeClass::Max_Passengers(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoTypeClass::Max_Passengers(void) const");
#endif
	if (IsTransporter) {
		return(5);
	}
	return(0);
}


/***********************************************************************************************
 * TechnoClass::Record_The_Kill -- Records the death of this object.                           *
 *                                                                                             *
 *    This routine is used to record the death of this object. It will handle updating the     *
 *    owner house with the kill record as well as springing any trigger events associated with *
 *    this object's death.                                                                     *
 *                                                                                             *
 * INPUT:   source   -- Pointer to the source of this object's death (if there is a source).   *
 *                                                                                             *
 *          house    -- Source of the damage if no source is available.                        *
 *                                                                                             *
 *          sold     -- True if this object was sold, not killed. This changes the handling.   *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/08/1995 JLB : Created.                                                                 *
 *   08/23/1995 JLB : Building loss is only counted if it received damage.                     *
 *=============================================================================================*/
void TechnoClass::Record_The_Kill(TechnoClass * source, HousesType house, bool sold)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Record_The_Kill(TechnoClass * source, HousesType house, bool sold)");
#endif
	/*
	**	Handle any trigger event associated with this object.
	*/
	if (Trigger && source) Trigger->Spring(EVENT_ATTACKED, this);

	if (Trigger && source) Trigger->Spring(EVENT_DISCOVERED, this);

	if (Trigger) Trigger->Spring(EVENT_DESTROYED, this);

	HousesType killhouse = HOUSE_NONE;
	/*
	**	Normally, no object or house should ever be given as argument if this
	**	was sold, but let's just make sure.
	*/
	if (!sold) {
		if (source) {
			/*
			**	Call the explicity cast versions of the Made_A_Kill function. This
			**	is necessary because we don't want to add a virtual function to the
			**	CrewClass. Doing so would complicate the save/load process.
			*/
			switch (source->What_Am_I()) {
				case RTTI_INFANTRY:
					((InfantryClass *)source)->Made_A_Kill();
					break;

				case RTTI_UNIT:
					((UnitClass *)source)->Made_A_Kill();
					break;

				case RTTI_BUILDING:
					((BuildingClass *)source)->Made_A_Kill();
					break;

				case RTTI_AIRCRAFT:
					((AircraftClass *)source)->Made_A_Kill();
					break;
			}
			killhouse = source->Owner();
		} else {
			killhouse = house;
		}
	}
	HouseClass * killcred = NULL;
	if (killhouse != HOUSE_NONE && killhouse != *House) {
		House->WhoLastHurtMe = house;
		killcred = HouseClass::As_Pointer(killhouse);
	}

	switch (What_Am_I()) {
		case RTTI_BUILDING:
			// Nyerguds's C&C Patch Project v1.04: Fix loss registration for sold objects.
			// Changed the losses suppression system for sales to be usable for all types.
			if (!sold) House->BuildingsLost++;
#ifdef NYERPATCH_OBSOLETE
			if ( ((BuildingClass *)this)->WhoLastHurtMe != HOUSE_NONE) {
				House->BuildingsLost++;
			}
#endif
			if (killcred) {
				if (GameToPlay == GAME_INTERNET) {
					killcred->DestroyedBuildings->Increment_Unit_Total(((BuildingClass*)this)->Class->Type);
				}
				killcred->BuildingsKilled[Owner()]++;
			}

			/*
			** If the map is displaying the multiplayer player names & their
			** # of kills, tell it to redraw.
			*/
			if (Map.Is_Player_Names()) {
				Map.Player_Names(true);
			}
			break;


		case RTTI_AIRCRAFT:
			// Nyerguds's C&C Patch Project v1.04: Fix loss registration for sold objects.
			if (!sold) House->UnitsLost++;
			if (killcred) {
				if (GameToPlay == GAME_INTERNET) {
					killcred->DestroyedAircraft->Increment_Unit_Total(((AircraftClass*)this)->Class->Type);
				}
				killcred->UnitsKilled[Owner()]++;
			}
			/*
			** If the map is displaying the multiplayer player names & their
			** # of kills, tell it to redraw.
			*/
			if (Map.Is_Player_Names()) {
				Map.Player_Names(true);
			}
			break;


		case RTTI_INFANTRY:
			// Nyerguds's C&C Patch Project v1.04: Fix loss registration for sold objects.
			if (!sold) House->UnitsLost++;
			if (killcred) {
				if (GameToPlay == GAME_INTERNET) {
					killcred->DestroyedInfantry->Increment_Unit_Total(((InfantryClass*)this)->Class->Type);
				}
				killcred->UnitsKilled[Owner()]++;
			}
			/*
			** If the map is displaying the multiplayer player names & their
			** # of kills, tell it to redraw.
			*/
			if (Map.Is_Player_Names()) {
				Map.Player_Names(true);
			}
			break;


		case RTTI_UNIT:
			// Nyerguds's C&C Patch Project v1.04: Fix loss registration for sold objects.
			if (!sold) House->UnitsLost++;
			if (killcred) {
				if (GameToPlay == GAME_INTERNET) {
					killcred->DestroyedUnits->Increment_Unit_Total(((UnitClass*)this)->Class->Type);
				}
				killcred->UnitsKilled[Owner()]++;
			}

			/*
			** If the map is displaying the multiplayer player names & their
			** # of kills, tell it to redraw.
			*/
			if (Map.Is_Player_Names()) {
				Map.Player_Names(true);
			}
			break;

		default:
			break;
	}
}


/***********************************************************************************************
 * TechnoClass::Nearby_Location -- Radiates outward looking for clear cell nearby.             *
 *                                                                                             *
 *    This routine is used to find a nearby location from center of this object. It can lean   *
 *    toward finding a location closest to an optional object.                                 *
 *                                                                                             *
 * INPUT:   object   -- Optional object that the finding algorithm will try to find a close    *
 *                      spot to.                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the cell that is closest to this object.                              *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/06/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
CELL TechnoClass::Nearby_Location(TechnoClass const * ) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("CELL TechnoClass::Nearby_Location(TechnoClass const * ) const");
#endif
	/*
	**	Radiate outward from the object's location, looking for the best
	**	target.
	*/
	CELL best = 0;
	CELL cell = Coord_Cell(Center_Coord());
	for (int radius = 0; radius < MAP_CELL_W/2; radius++) {

		/*
		**	Scan the top and bottom rows of the "box".
		*/
		for (int x = -radius; x <= radius; x++) {
			CELL newcell = cell + XY_Cell(x, -radius);
			if (Map.In_Radar(newcell) && Map[newcell].Is_Generally_Clear()) {
				best = newcell;
			}

			newcell = cell + XY_Cell(x, radius);
			if (Map.In_Radar(newcell) && Map[newcell].Is_Generally_Clear()) {
				best = newcell;
			}
		}

		/*
		**	Scan the left and right columns of the "box".
		*/
		for (int y = -(radius-1); y < radius; y++) {
			CELL newcell = cell + XY_Cell(-radius, y);
			if (Map.In_Radar(newcell) && Map[newcell].Is_Generally_Clear()) {
				best = newcell;
			}

			newcell = cell + XY_Cell(radius, y);
			if (Map.In_Radar(newcell) && Map[newcell].Is_Generally_Clear()) {
				best = newcell;
			}
		}

		if (best) break;
	}

	return(best);
}


/***********************************************************************************************
 * TechnoClass::Do_Uncloak -- Cause the stealth tank to uncloak.                               *
 *                                                                                             *
 *    This routine will start the stealth tank to uncloak.                                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Do_Uncloak(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Do_Uncloak(void)");
#endif
	if (IsCloakable && (Cloak == CLOAKED || Cloak == CLOAKING)) {
		Sound_Effect(VOC_CLOAK, Coord);
		Cloak = UNCLOAKING;
		CloakingDevice.Set_Stage(0);
		CloakingDevice.Set_Rate(1);

		// Nyerguds's C&C Patch Project v1.04: Recheck placement check on object cloak change.
		Map.Recheck_Placement();
	}
}


/***********************************************************************************************
 * TechnoClass::Do_Cloak -- Start the object into cloaking stage.                              *
 *                                                                                             *
 *    This routine will start the object into its cloaking state.                              *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Do_Cloak(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Do_Cloak(void)");
#endif
	if (IsCloakable && (Cloak == UNCLOAKED || Cloak == UNCLOAKING)) {
		Sound_Effect(VOC_CLOAK, Coord);
		Detach_All(false);
		Cloak = CLOAKING;
		CloakingDevice.Set_Stage(0);
		CloakingDevice.Set_Rate(1);

		// Nyerguds's C&C Patch Project v1.04: Recheck placement check on object cloak change.
		Map.Recheck_Placement();
	}
}


/***********************************************************************************************
 * TechnoClass::Do_Shimmer -- Causes this object to shimmer if it is cloaked.                  *
 *                                                                                             *
 *    This routine is called when this object should shimmer. If the object is cloaked, then   *
 *    a shimmering effect (partial decloak) occurs. For objects that are not cloaked, no       *
 *    affect occurs.                                                                           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Do_Shimmer(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Do_Shimmer(void)");
#endif
	if (IsCloakable && Cloak == CLOAKED) {
		Cloak = CLOAKING;
		CloakingDevice.Set_Stage(MAX_UNCLOAK_STAGE/2);
		CloakingDevice.Set_Rate(1);

		// Nyerguds's C&C Patch Project v1.04: Recheck placement check on object cloak change.
		Map.Recheck_Placement();
	}
}


/***********************************************************************************************
 * TechnoClass::Visual_Character -- Determine the visual character of the object.              *
 *                                                                                             *
 *    This routine will determine how this object should be drawn. Typically, this is the      *
 *    unmodified visible state, but cloaked objects have a different character.                *
 *                                                                                             *
 * INPUT:   raw   -- Should the check be based on the unmodified cloak condition of the        *
 *                   object? If false, then an object owned by the player will never become    *
 *                   completely invisible.                                                     *
 *                                                                                             *
 * OUTPUT:  Returns with the visual character to use when displaying this object.              *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/07/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
VisualType TechnoClass::Visual_Character(bool raw)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("VisualType TechnoClass::Visual_Character(bool raw)");
#endif
	/*
	**	When uncloaked or in map editor mode, always draw the object normally.
	*/
	if (Cloak == UNCLOAKED || Debug_Map) return(VISUAL_NORMAL);

	/*
	**	A cloaked unit will not be visible at all unless it is owned
	**	by the player.
	*/
	if (Cloak == CLOAKED) {
		if (!raw && IsOwnedByPlayer) return(VISUAL_SHADOWY);
		return(VISUAL_HIDDEN);
	}

	int stage = CloakingDevice.Fetch_Stage();
	if (Cloak == UNCLOAKING) stage = MAX_UNCLOAK_STAGE - stage;
	if (stage <= 0) {
		return(VISUAL_NORMAL);
	}

	stage = Cardinal_To_Fixed(MAX_UNCLOAK_STAGE, stage);

	if (stage < 0x0040) return(VISUAL_INDISTINCT);
	if (stage < 0x0080) return(VISUAL_DARKEN);
	if (stage < 0x00C0) return(VISUAL_SHADOWY);
	if (!raw && IsOwnedByPlayer) return(VISUAL_SHADOWY);
	if (stage < 0x00FF) return(VISUAL_RIPPLE);
	return(VISUAL_HIDDEN);
}


/***********************************************************************************************
 * TechnoClass::Techno_Draw_Object -- General purpose draw object routine.                     *
 *                                                                                             *
 *    This routine is used to draw the object. It will handle any remapping or cloaking        *
 *    effects required. This logic is isolated here since all techno object share the same     *
 *    render logic when it comes to remapping and cloaking.                                    *
 *                                                                                             *
 * INPUT:   shapefile   -- Pointer to the shape file that the shape will be drawn from.        *
 *                                                                                             *
 *          shapenum    -- The shape number of the object in the file to use.                  *
 *                                                                                             *
 *          x,y         -- Center pixel coordinate to use for rendering this object.           *
 *                                                                                             *
 *          window      -- The clipping window to use when rendering.                          *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Techno_Draw_Object(void const * shapefile, int shapenum, int x, int y, WindowNumberType window)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Techno_Draw_Object(void const * shapefile, int shapenum, int x, int y, WindowNumberType window)");
#endif
	if (shapefile) {
		VisualType visual = Visual_Character();
		void const * remap = Remap_Table();

		if (visual != VISUAL_HIDDEN && visual != VISUAL_RIPPLE) {
			if (visual == VISUAL_SHADOWY) {
				CC_Draw_Shape(shapefile, shapenum, x, y, window, SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_FADING|SHAPE_PREDATOR, NULL, Map.FadingShade);
			} else {
				CC_Draw_Shape(shapefile, shapenum, x, y, window, SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_FADING|SHAPE_GHOST, remap, Map.UnitShadow);
			}
			if (visual == VISUAL_DARKEN) {
				CC_Draw_Shape(shapefile, shapenum, x, y, window, SHAPE_PREDATOR|SHAPE_CENTER|SHAPE_WIN_REL|SHAPE_FADING, remap, Map.FadingShade);
			}
		}
		if (visual != VISUAL_NORMAL && visual != VISUAL_HIDDEN) {
			CC_Draw_Shape(shapefile, shapenum, x, y, window, SHAPE_PREDATOR|SHAPE_CENTER|SHAPE_WIN_REL);
		}
	}
}


/***********************************************************************************************
 * TechnoClass::Remap_Table -- Fetches the appropriate remap table to use.                     *
 *                                                                                             *
 *    This routine is used to fetch the appropriate remap table to use for this object.        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the remap table to use for this object.                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void const * TechnoClass::Remap_Table(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void const * TechnoClass::Remap_Table(void)");
#endif
	return(Techno_Type_Class()->Remap_Table(House, IsBlushing));
}


/***********************************************************************************************
 * TechnoClass::Detach -- Handles removal of target from tracking system.                      *
 *                                                                                             *
 *    This routine is called when the specified object is about to be removed from the game    *
 *    system. The target object is removed from any tracking computers that this object may    *
 *    have.                                                                                    *
 *                                                                                             *
 * INPUT:   target   -- The target object (as a target value) that is being removed from the   *
 *                      game.                                                                  *
 *                                                                                             *
 *          all      -- Is the target about to die? A false value might indicate that the      *
 *                      object is merely cloaking. In such a case, radio contact will not      *
 *                      be affected.                                                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Detach(TARGET target, bool all)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Detach(TARGET target, bool all)");
#endif
	RadioClass::Detach(target, all);

	if (SuspendedMission != MISSION_NONE && SuspendedTarCom == target) {
		SuspendedMission = MISSION_NONE;
		SuspendedTarCom = TARGET_NONE;
	}

	/*
	**	If the targeting computer is assigned to the target, then the targeting
	**	computer must be cleared.
	*/
	if (TarCom == target) {
		Assign_Target(TARGET_NONE);
		Restore_Mission();
	}

	/*
	**	If it is in radio contact with another object, then that radio contact
	**	must be broken.
	*/
	if (all && In_Radio_Contact() && Contact_With_Whom()->As_Target() == target) {
		Transmit_Message(RADIO_OVER_OUT);
	}
}


/***********************************************************************************************
 * TechnoClass::Kill_Cargo -- Destroys any cargo attached to this object.                      *
 *                                                                                             *
 *    This routine handles the destruction of any cargo this object may contain. Typical of    *
 *    this would be when a transport helicopter gets destroyed.                                *
 *                                                                                             *
 * INPUT:   source   -- The source of the destruction of the cargo.                            *
 *                                                                                             *
 *          house    -- Source of the damage if no source is available.                        *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Kill_Cargo(TechnoClass * source, HousesType house)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Kill_Cargo(TechnoClass * source, HousesType house)");
#endif
	bool had_overflow = false;
	while (Is_Something_Attached()) {
		FootClass * foot = Detach_Object();
		if (foot) {
			RTTIType otype = foot->What_Am_I();
			// Nyerguds's C&C Patch Project v1.04: Fix "Unable to build more" logic.
			// If heap was in overflow state, this removal will reset the greyed out contruction options.
			if (TechnoTypeClass::Is_Heap_Full(otype)) {
				Map.Column[Map.Which_Column(otype)].Flag_To_Redraw();
			}
			foot->Record_The_Kill(source, house);
			delete foot;
		}
	}
}


/***********************************************************************************************
 * TechnoClass::Dump_Cargo -- Makes this object dump its passengers on the current location.   *
 *                                                                                             *
 *    When an object is sold or dies, and it contains passengers, they usually don't just      *
 *    vanish. This routine takes care of putting them on the map and making them spread out.   *
 *    Dump_Cargo - Created for Nyerguds's C&C Patch Project v1.04.                             *
 *                                                                                             *
 * INPUT:   damage  -- Maximum damage % (fixed point 0-256) taken by the ejected passengers.   *
 *                                                                                             *
 *          select  -- True if the ejected crew should be selected.                            *
 *                                                                                             *
 *          source  -- If any crew dies or unlimbo fails, this Techno wil be marked as killer. *
 *                                                                                             *
 *          house   -- Source of the damage if no source is available.                         *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   - This function will only work correctly if Mark(MARK_UP) is called before it,  *
 *               so the object itself is not obstructing the cell. Usually, this is called     *
 *               when the unit will vanish anyway, so it is pointless to include any logic     *
 *               here to mark it up at the start and down again at the end.                    *
 *                                                                                             *
 *             - If "select" is enabled, the calling function needs to take care of enabling   *
 *               AllowVoice. This function will disable AllowVoice after selecting one unit.   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/08/2025 MM  : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Dump_Cargo(int damage, bool select, TechnoClass * source, HousesType house)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Dump_Cargo(int damage, bool select, TechnoClass * source, HousesType house)");
#endif
	bool had_overflow = false;
	while (Is_Something_Attached()) {
		FootClass * foot = Detach_Object();
		if (!foot) continue; // Not sure how this can happen		
		bool exited = false;
		COORDINATE spawncoord = Coord;
		CELL newcell = 0;
		if (foot->Is_Infantry()) {
			FacingType toface = FACING_N + Random_Pick(0, 7);
			CELL curcell = Coord_Cell(Coord);
			CellClass * cellptr = &Map[curcell];
			for (FacingType face = FACING_N; face < FACING_COUNT; face++) {
				FacingType newface = toface + face;
				if (!cellptr->Adjacent_Is_Valid(newface)) {
					continue;
				}
				CELL tmpcell = Adjacent_Cell(curcell, newface);
				if (foot->Can_Enter_Cell(tmpcell) == MOVE_OK) {
					newcell = tmpcell;
					break;
				}
			}
			spawncoord = cellptr->Closest_Free_Spot(Coord, false);
			if (spawncoord == 0L) {
				spawncoord = Coord;
			}
		}
		int strength = foot->Strength;
		if (damage >= 256) {
			strength = 0;
		} else if (damage > 0) {
			int randomdamage = Random_Pick(0, damage);
			int maxstr = foot->Techno_Type_Class()->MaxStrength;
			int hurt = Fixed_To_Cardinal(maxstr, randomdamage);
			// Damage was not 100%, so never deal 100% damage, regardless of rounding.
			if (hurt >= maxstr) hurt--;
			strength -= hurt;
			if (strength > 0) {
				foot->Strength = strength;
			}
		}
		ScenarioInit++;
		exited = foot->Unlimbo(spawncoord, DIR_N);
		ScenarioInit--;
		if (!exited) {
			foot->Record_The_Kill(source, house);
			RTTIType otype = foot->What_Am_I();
			// Nyerguds's C&C Patch Project v1.04: Fix "Unable to build more" logic.
			// Something failed to unload and was deleted while its heap was in overflow state.
			// This removal will unlock contruction options.
			if (TechnoTypeClass::Is_Heap_Full(otype)) {
				Map.Column[Map.Which_Column(otype)].Flag_To_Redraw();
			}
			delete foot;
			continue;
		}
		if (strength <= 0) {
			// Visibly kill off the unit, so the player knows why it's gone.
			int hurt = 1000;
			// Artificially lower HP first, so it absolutely dies.
			foot->Strength = 1;
			foot->Take_Damage(hurt, 0, WARHEAD_AP, source);
		} else {
			// Nyerguds's C&C Patch Project v1.04: Look around when exiting.
			// This fix was taken from the C&C Remaster.
			foot->Look(false);
			if (newcell != 0) {
				foot->Assign_Mission(MISSION_MOVE);
				foot->Assign_Destination(::As_Target(newcell));
			} else {
				foot->Scatter();
			}
			if (select) {
				// Calling function needs to take care of enabling AllowVoice.
				bool selectok = foot->Select();
				if (AllowVoice && selectok) {
					AllowVoice = false;
				}
			}
		}
	}
}


/***********************************************************************************************
 * TechnoClass::Crew_Type -- Fetches the kind of crew this object contains.                    *
 *                                                                                             *
 *    This routine is called when generating survivors to this object. This routine returns    *
 *    the type of survivor to generate.                                                        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the infantry type of a survivor.                                           *
 *                                                                                             *
 * WARNINGS:   This routine is designed to be called repeatedly. Once for each survivor to     *
 *             generate.                                                                       *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
InfantryType TechnoClass::Crew_Type(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("InfantryType TechnoClass::Crew_Type(void) const");
#endif
	InfantryType infantry = INFANTRY_E1;
	if (House->ActLike == HOUSE_NEUTRAL) {
		infantry = Random_Pick(INFANTRY_C1, INFANTRY_C9);
	} else {
		if (Techno_Type_Class()->Primary == WEAPON_NONE && Random_Pick(0, 6) == 1) {
			if (Random_Pick(0, 1) == 0) {
				infantry = INFANTRY_C1;
			} else {
				infantry = INFANTRY_C7;
			}
		}
	}
	return(infantry);
}


/***********************************************************************************************
 * TechnoClass::Value -- Fetches the target value for this object.                             *
 *                                                                                             *
 *    This routine is used to fetch the target value for this object. The greater the value    *
 *    returned, the better this object is as a target.                                         *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the target value for this object.                                     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *   08/16/1995 JLB : Adjusted for early mission lame-out.                                     *
 *=============================================================================================*/
int TechnoClass::Value(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoClass::Value(void) const");
#endif
	int value = 0;

	/*
	**	In early missions, contents of transports are not figured
	**	into the total value. - 8/16/95
	*/
	// Nyerguds's C&C Patch Project v1.04: Include all buildlevel 8 logic in Hard mode.
	// Also, disable permanently on Easy mode.
	if (GameToPlay != GAME_NORMAL || (!Special.IsEasy && (BuildLevel > 8 || Special.IsDifficult))) {
		if (Is_Something_Attached()) {
			FootClass * object = Attached_Object();

			while (object) {
				value += object->Value();
				object = (FootClass *)object->Next;
			}
		}
	}
	return Risk() + Techno_Type_Class()->Reward + value;
}


/***********************************************************************************************
 * TechnoClass::Threat_Range -- Returns the range to scan based on threat control.             *
 *                                                                                             *
 *    This routine will return the range to scan based on the control value specified. The     *
 *    value returned by this routine is typically used when scanning for enemies.              *
 *                                                                                             *
 * INPUT:   control  -- The range control parameter.                                           *
 *                      0  = Use weapon range (zero is returned in this special case).         *
 *                      -1 = Scan without range restrictions (-1 is returned in this case).    *
 *                      1  = Scan up to twice weapon range.                                    *
 *                                                                                             *
 * OUTPUT:  Returns with a range (or special value) that can be used in the threat scan        *
 *          process. If zero is returned, then always check threat against In_Range(). If      *
 *          -1 is returned, then no range limitation restriction exists.                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoClass::Threat_Range(int control) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoClass::Threat_Range(int control) const");
#endif
	if (control == -1) return(-1);
	if (control == 0) return(0);

	int range = MAX(Weapon_Range(0), Weapon_Range(1));
	range *= 2;
	range = Bound(range, 0x0000, 0x0A00);
	return(range);
}


/***********************************************************************************************
 * TechnoClass::Base_Is_Attacked -- Handle panic response to base being attacked.              *
 *                                                                                             *
 *    This routine is called when the base is being attacked. It will pull units off of the    *
 *    field and send them back to defend the base. This routine will make taking an enemy      *
 *    base much more difficult.                                                                *
 *                                                                                             *
 * INPUT:   enemy -- Pointer to the enemy object that did the damage on the base.              *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This routine can drastically affect the game play. The computer will probably   *
 *             call off its attacks as a result.                                               *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Commented.                                                               *
 *=============================================================================================*/
void TechnoClass::Base_Is_Attacked(TechnoClass const *enemy)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Base_Is_Attacked(TechnoClass const *enemy)");
#endif
	FootClass *defender[6];
	int value[6];
	int count = 0;
	int weakest = 0;
	int desired = enemy->Risk() * 2;
	int risktotal = 0;

	/*
	** Humans have to deal with their own base is attacked problems.
	*/
	if (!enemy || House->Is_Ally(enemy) || House->IsHuman) {
		return;
	}

	/*
	**	Don't overreact if this building can defend itself.
	*/
	if (Techno_Type_Class()->Primary != WEAPON_NONE) return;

	/*
	** If the enemy is not an infantry or a unit there is not much we can
	** do about it.
	*/
	if (enemy->What_Am_I() != RTTI_INFANTRY && enemy->What_Am_I() != RTTI_UNIT ) {
		return;
	}

	/*
	**	If the enemy is a gunboat, then don't do anything.
	*/
	if (enemy->What_Am_I() == RTTI_UNIT && (*((UnitClass const *)enemy) == UNIT_GUNBOAT || *((UnitClass const *)enemy) == UNIT_HOVER)) {
		return;
	}

	/*
	** If the threat has already been dealt with then we don't need to do
	** any work.  Check for that here.
	*/
	if (!((FootClass *)enemy)->BaseAttackTimer.Expired()) {
		return;
	}

	/*
	** We will need units to defend our base.  We need to suspend teams until
	** the situation has been dealt with.
	*/
	TeamClass::Suspend_Teams(20);
	int index = 0;
	/*
	** Loop through the infantry looking for those who are capable of going
	** on a rescue mission.
	*/
	for (index = 0; index < Infantry.Count() && desired > 0; index++) {
	 	InfantryClass * infantry = Infantry.Ptr(index);
		if (infantry && infantry->Owner() == Owner()) {

			/*
			**	Never recruite sticky guard units to defend a base.
			*/
			if (infantry->Mission == MISSION_STICKY || infantry->Mission == MISSION_SLEEP) continue;

			/*
			** Find the amount of threat that this unit can apply to the
			** enemy.
			*/
			int threat = infantry->Rescue_Mission(enemy->As_Target());

			/*
			** If it can't apply any threat then do just skip it and do not
			** add it to the list.
			*/
			if (!threat) {
				continue;
			}

			/*
			** If the value returned is negative then this unit is already
			** assigned to fighting the enemy, so subtract its value from
			** the enemys desired value.
			*/
			if (threat < 0) {
				desired += threat;
				continue;
			}

			if (count < 6) {
				defender[count] = (FootClass *)infantry;
				value[count] = threat;
				count++;
				continue;
			}

			if (threat > weakest) {
				int newweakest = threat;

				for (int lp = 0; lp < count; lp ++) {
					if (value[lp] == weakest) {
						value[lp] = threat;
						defender[lp] = (FootClass *) infantry;
						continue;
					}
					if (value[count] < newweakest) {
						newweakest = value[lp];
					}
				}
				weakest = newweakest;
			}
		}
	}

	/*
	** Loop through the units looking for those who are capable of going
	** on a rescue mission.
	*/
	for (index = 0; index < Units.Count() && desired > 0; index++) {
	 	UnitClass * unit = Units.Ptr(index);
		if (unit && unit->Owner() == Owner()) {

			/*
			**	Never recruite sticky guard units to defend a base.
			*/
			if (unit->Mission == MISSION_STICKY || unit->Mission == MISSION_SLEEP) continue;

			/*
			** Find the amount of threat that this unit can apply to the
			** enemy.
			*/
			int threat = unit->Rescue_Mission(enemy->As_Target());

			/*
			** If it can't apply any threat then do just skip it and do not
			** add it to the list.
			*/
			if (!threat) {
				continue;
			}

			/*
			** If the value returned is negative then this unit is already
			** assigned to fighting the enemy, so subtract its value from
			** the enemys desired value.
			*/
			if (threat < 0) {
				desired += threat;
				continue;
			}

			if (count < 6) {
				defender[count] = (FootClass *)unit;
				value[count] = threat;
				count++;
				continue;
			}
			if (threat > weakest) {
				int newweakest = threat;

				for (int lp = 0; lp < count; lp ++) {
					if (value[lp] == weakest) {
						value[lp] = threat;
						defender[lp] = (FootClass *) unit;
						continue;
					}
					if (value[count] < newweakest) {
						newweakest = value[lp];
					}
				}
				weakest = newweakest;
			}
		}
	}

	if (desired > 0) {

		/*
		** Sort the defenders by value, this doesn't take very long and will
		** help the closest defenders to respond.
		*/
		int lp = 0;
		for (lp = 0; lp < count - 1; lp ++) {
			for (int lp2 = lp + 1; lp2 < count; lp2++) {
				if (value[lp] < value[lp2]) {

					value[lp] 	^= value[lp2];
					value[lp2]	^= value[lp];
					value[lp]	^= value[lp2];

					FootClass *temp;
					temp				= defender[lp];
					defender[lp]	= defender[lp2];
					defender[lp2]  = temp;
				}
			}
		}

		for (lp = 0; lp < count; lp ++) {
			defender[lp]->Assign_Mission(MISSION_RESCUE);
			defender[lp]->Assign_Target(enemy->As_Target());
			risktotal += defender[lp]->Risk();
			if (risktotal > desired) {
				break;
			}
		}
	}

	if (risktotal > desired) {
		((FootClass *)enemy)->BaseAttackTimer.Set(15 * 15);
	}
}


/***********************************************************************************************
 * TechnoClass::Get_Ownable -- Fetches the ownable bits for this object.                       *
 *                                                                                             *
 *    This routine will return the ownable bits for this object. The ownable bits represent    *
 *    the houses that are allowed to own this object.                                          *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the ownable bits for this object.                                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
unsigned char TechnoClass::Get_Ownable(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("unsigned char TechnoClass::Get_Ownable(void) const");
#endif
	return ((TechnoTypeClass const &)Class_Of()).Ownable;
}


/***********************************************************************************************
 * TechnoClass::Is_Techno -- Confirms that this is a TechnoClass object.                       *
 *                                                                                             *
 *    This routine is called to confirm if this object is derived from the TechnoClass         *
 *    object. At this level, the return value will always be true.                             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Is this object a TechnoClass or derived from it?                                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Is_Techno(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Is_Techno(void) const");
#endif
	return(true);
}


/***********************************************************************************************
 * TechnoClass::Risk -- Fetches the risk associated with this object.                          *
 *                                                                                             *
 *    This routine is called when the risk value for this object needs to be determined.       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the risk value for this object.                                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoClass::Risk(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoClass::Risk(void) const");
#endif
	return(Techno_Type_Class()->Risk);
}


/***********************************************************************************************
 * TechnoClass::Tiberium_Load -- Fetches the current tiberium load percentage.                 *
 *                                                                                             *
 *    This routine will return the current Tiberium load (expressed as a fixed point fraction) *
 *    that this object currently contains. Typical implementor of this function would be       *
 *    the harvester. Any object that can return a non-zero value should derive from this       *
 *    function in order to return the appropriate value.                                       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the current Tiberium load expressed as a fixed point number.          *
 *          0x0000   = empty                                                                   *
 *          0x0080   = half full                                                               *
 *          0x0100   = full                                                                    *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoClass::Tiberium_Load(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoClass::Tiberium_Load(void) const");
#endif
	return(0x0000);
}


/***********************************************************************************************
 * TechnoClass::Desired_Load_Dir -- Fetches loading parameters for this object.                *
 *                                                                                             *
 *    This routine is called when an object desires to load up on this object. The object      *
 *    desiring to load is specified. The cell that the loading object should move to is        *
 *    determined. The direction that this object should face is also calculated. This routine  *
 *    will be overridden by those objects that can actually load up passengers.                *
 *                                                                                             *
 * INPUT:   object   -- The object that is desiring to load up.                                *
 *                                                                                             *
 *          moveto   -- Reference to the cell that the loading object should move to before    *
 *                      the final load process occurs (this value will be filled in).          *
 *                                                                                             *
 * OUTPUT:  Returns with the direction that the transport object should face.                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
DirType TechnoClass::Desired_Load_Dir(ObjectClass * , CELL & moveto) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("DirType TechnoClass::Desired_Load_Dir(ObjectClass * , CELL & moveto) const");
#endif
	moveto = 0;
	return(DIR_N);
}


/***********************************************************************************************
 * TechnoClass::Pip_Count -- Fetches the number of pips to display on this object.             *
 *                                                                                             *
 *    This routine will return the number of pips to display on this object when the object    *
 *    is selected. The default condition is to return no pips at all. This routine is          *
 *    derived for those objects that can have pips.                                            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of pips to display on this object when selected.           *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoClass::Pip_Count(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoClass::Pip_Count(void) const");
#endif
	return(0);
}


/***********************************************************************************************
 * TechnoClass::Fire_Direction -- Fetches the direction projectile fire will take.             *
 *                                                                                             *
 *    This routine will fetch the direction that a fired projectile will take. This is         *
 *    usually the facing of the object's weapon. This routine will be derived for the objects  *
 *    that have their weapon barrel facing a different direction than the body.                *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the direction a fired projectile will take.                           *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
DirType TechnoClass::Fire_Direction(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("DirType TechnoClass::Fire_Direction(void) const");
#endif
	return(PrimaryFacing.Current());
}


/***********************************************************************************************
 * TechnoClass::Response_Select -- Handles the voice response when selected.                   *
 *                                                                                             *
 *    This routine is called when a voice reponse to a select action is desired. This routine  *
 *    should be overridden for any object that actually has a voice response.                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This routine can generate an audio response.                                    *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Response_Select(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Response_Select(void)");
#endif
}


/***********************************************************************************************
 * TechnoClass::Response_Move -- Handles the voice repsonse to a movement request.             *
 *                                                                                             *
 *    This routine is called when a voice response to a movement order is desired. This        *
 *    routine should be overridden for any object that actually has a voice response.          *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This can generate an audio repsonse.                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Response_Move(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Response_Move(void)");
#endif
}


/***********************************************************************************************
 * TechnoClass::Response_Attack -- Handles the voice response when given attack order.         *
 *                                                                                             *
 *    This routine is called when a voice response to an attack order is desired. This routine *
 *    should be overridden for any object that actually have a voice response.                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This can generate an audio response.                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Response_Attack(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Response_Attack(void)");
#endif
}



/***********************************************************************************************
 * TechnoClass::Response_Sabotage -- Handles the voice response when given sabotage order.     *
 *                                                                                             *
 *    This routine is called when a voice response to a sabotage order is desired. This        *
 *    routine should be overridden for any object that actually has a voice response.          *
 *    Response_Sabotage - Created for Nyerguds's TUC Quick Fix Patch v1.02.                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This can generate an audio response.                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/06/2025 MM : Created.                                                                  *
 *=============================================================================================*/
void TechnoClass::Response_Sabotage(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Response_Sabotage(void)");
#endif
}


/***********************************************************************************************
 * TechnoClass::Response_Ready -- Handles the voice response when announcing readiness.        *
 *                                                                                             *
 *    This routine is called when the object announces that it is no longer in a state of      *
 *    maintenance, and can now be returned to the battlefield. This is used to announce        *
 *    the end of repair or rearm operations.                                                   *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This routine can generate an audio response.                                    *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   31/07/2026 MM : Created.                                                                  *
 *=============================================================================================*/
void TechnoClass::Response_Ready(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Response_Ready(void)");
#endif
}


/***********************************************************************************************
 * TechnoClass::Target_Something_Nearby -- Handles finding and assigning a nearby target.      *
 *                                                                                             *
 *    This routine will search for a nearby target and assign it to this object's TarCom.      *
 *    The method to use when scanning for a target is controlled by the parameter passed.      *
 *                                                                                             *
 * INPUT:   threat   -- The threat control parameter used to control the range searched. The   *
 *                      only values recognized are THREAT_RANGE and THREAT_AREA.               *
 *                                                                                             *
 * OUTPUT:  Was a suitable target aquired and assigned to the TarCom?                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Target_Something_Nearby(ThreatType threat)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Target_Something_Nearby(ThreatType threat)");
#endif
	threat = threat & (THREAT_RANGE|THREAT_AREA);

	/*
	**	Determine that if there is an existing target it is still legal
	**	and within range.
	*/
	if (Target_Legal(TarCom)) {
		if ((threat & THREAT_RANGE) && !In_Range(TarCom)) {
			Assign_Target(TARGET_NONE);
		}
	}

	/*
	**	If there is no target, then try to find one and assign it as
	**	the target for this unit.
	*/
	if (!Target_Legal(TarCom)) {
		Assign_Target(Greatest_Threat(threat));
	}

	/*
	**	Return with answer to question: Does this unit have a target?
	*/
	return(Target_Legal(TarCom));
}


/***********************************************************************************************
 * TechnoClass::Exit_Object -- Causes specified object to leave this object.                   *
 *                                                                                             *
 *    This routine is called when there is an attached object that should detach and leave     *
 *    this object. Typical of this would be the refinery and APC.                              *
 *                                                                                             *
 * INPUT:   object   -- The object that is trying to leave this object.                        *
 *                                                                                             *
 * OUTPUT:  Was the object successfully launched from this object? Failure might indicate that *
 *          there is insufficient room to detach the specified object.                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
ObjExitResultType TechnoClass::Exit_Object(TechnoClass *)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ObjExitResultType TechnoClass::Exit_Object(TechnoClass *)");
#endif
	return(OBJEXIT_FAILED);
}


/***********************************************************************************************
 * TechnoClass::Random_Animate -- Performs some idle animation for the object.                 *
 *                                                                                             *
 *    This is a maintenance routine that is called when the object might want to check to see  *
 *    if it should go into some idle animation. Infantry are a good example of objects that    *
 *    perform idle animations. This routine must be overridden by the derived object types     *
 *    in order to give it some functionality.                                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Random_Animate(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Random_Animate(void)");
#endif
}


/***********************************************************************************************
 * TechnoClass::Assign_Destination -- Assigns movement destination to the object.              *
 *                                                                                             *
 *    This routine is called when the object needs to have a new movement destination          *
 *    assigned. This routine must be overridden since at this level, movement is not allowed.  *
 *                                                                                             *
 * INPUT:   destination -- The destination to assign to this object.                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Assign_Destination(TARGET )
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Assign_Destination(TARGET )");
#endif
}


/***********************************************************************************************
 * TechnoClass::Scatter -- Causes the object to scatter to an adjacent cell.                   *
 *                                                                                             *
 *    This routine is called when the object needs to get out of the way. This might be as a   *
 *    result of combat or findpath reasons.                                                    *
 *                                                                                             *
 * INPUT:   coord    -- The source of the reason to scatter. The object should try to run      *
 *                      away from this coordinate.                                             *
 *                                                                                             *
 *          forced   -- Is the scatter a forced scatter? If false, then this is merely a       *
 *                      request that scattering might be a good idea.                          *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool TechnoClass::Scatter(COORDINATE , bool )
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool TechnoClass::Scatter(COORDINATE , bool )");
#endif
	return(false);
}


/***********************************************************************************************
 * TechnoClass::Enter_Idle_Mode -- Object enters its default idle condition.                   *
 *                                                                                             *
 *    This routine is called when the object should intelligently revert to an idle state.     *
 *    Typically this routine is called after some mission has completed. This routine must     *
 *    be overridden by the various object types. It is located at this level merely to provide *
 *    a virtual function entry point.                                                          *
 *                                                                                             *
 * INPUT:   initial  -- Is this called when the unit just leaves a factory or is initially     *
 *                      or is initially placed on the map?                                     *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Enter_Idle_Mode(bool )
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Enter_Idle_Mode(bool )");
#endif
}


/***********************************************************************************************
 * TechnoClass::Draw_Pips -- Draws the transport pips and other techno graphics.               *
 *                                                                                             *
 *    This routine is used to render the small transportation pip (occupant feedback graphic)  *
 *    used for transporter object. It will also display if the techno object is "primary"      *
 *    if necessary.                                                                            *
 *                                                                                             *
 * INPUT:   x,y   -- The pixel coordinate for the bottom left of the frame.                    *
 *                   The positions of the pips are calculated relative to this.                *
 *                                                                                             *
 *          window-- The window that pip clipping is relative to.                              *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void TechnoClass::Draw_Pips(int x, int y, WindowNumberType window)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void TechnoClass::Draw_Pips(int x, int y, WindowNumberType window)");
#endif
	int maxpips = Class_Of().Max_Pips();
	// Center location of first pip.
	int offset_x = 5;
	int offset_y = -3;

	if (maxpips > 0) {
		// Nyerguds's C&C Patch Project v1.04: Improved pip positions.
		// Ensure pip positions no longer get drawn over the edge of the selection box.
		int width,height;
		Class_Of().Dimensions(width, height);
		// pips width is (pips * 3 + 1); add 1 padding and 2 border.
		int pips_x = offset_x + (width < (maxpips * 3 + 4) ? 2 : 3);
		if (Techno_Type_Class()->IsTransporter) {

			/*
			**	Transporter type objects have a different graphic representation for the pips. The
			**	pip color represents the type of occupant.
			*/
			ObjectClass const * object = Attached_Object();
			for (int index = 0; index < maxpips; index++) {
				PipEnum pip = PIP_EMPTY;

				if (object) {
					pip = PIP_FULL;
					if (object->What_Am_I() == RTTI_INFANTRY) {
						InfantryClass * inf = ((InfantryClass *)object);
						if (*inf == INFANTRY_RAMBO) {
							pip = PIP_COMMANDO;
						} else if (*inf == INFANTRY_E7) {
							pip = PIP_ENGINEER;
						} else if (inf->Class->IsCivilian) {
							pip = PIP_CIVILIAN;
						}
					}
					object = object->Next;
				}
				CC_Draw_Shape(Class_Of().PipShapes, pip, x + pips_x + index*3, y + offset_y, window, SHAPE_CENTER|SHAPE_WIN_REL);
			}

		} else {

			/*
			**	Display number of how stocked up on ammo the unit is. This is also used
			**	to display the fullness rating for a harvester.
			*/
			int pips = Pip_Count();
			for (int index = 0; index < maxpips; index++) {
				CC_Draw_Shape(Class_Of().PipShapes, (index < pips) ? PIP_FULL : PIP_EMPTY, x + pips_x + index*3, y + offset_y, window, SHAPE_CENTER|SHAPE_WIN_REL);
			}
		}
		// If anything follows this, put it above the pips.
		offset_y -= 5;
	}

	/*
	**	Display whether this building is a leader or not.
	*/
	RTTIType tp = What_Am_I();
	if (IsLeader && tp == RTTI_BUILDING) {
		CC_Draw_Shape(Class_Of().PipShapes, PIP_PRIMARY, x + offset_x - 2, y + offset_y - 3, window, /*SHAPE_CENTER|*/SHAPE_WIN_REL);
		// If anything follows this, put it above the leader indication.
		offset_y -= 5;
	}

	/*
	**	Nyerguds's C&C Patch Project v1.04: Show group numbers.
	**	For player units, show whether they are in a Group.
	*/
	if (SmallScoreFontPtr && IsOwnedByPlayer
		&& (tp == RTTI_INFANTRY || tp == RTTI_UNIT || tp == RTTI_AIRCRAFT)
		&& ((FootClass *)this)->Group != (unsigned char)-1) {
	
		int group_x = x + 2;
		int group_y = y - 3 + offset_y;

		/*
		**	Get the window dimensions info. Fonts have no trim options, so only
		**	draw the number if it is fully inside the battlefield frame.
		*/
		int frmx = WindowList[window][WINDOWX] << 3;
		int frmy = WindowList[window][WINDOWY];
		int frmw = WindowList[window][WINDOWWIDTH] << 3;
		int frmh = WindowList[window][WINDOWHEIGHT];

		/*
		**	Transform the group number to the correct ASCII character.
		**	Input numbers differ from internal indices, so add one and wrap around.
		*/
		int group = (((FootClass *)this)->Group + 1) % 10;
		int groupchar = '0' + group;

		/*
		**	Get font symbol sizes. If the character has a Y offset, the
		**	space above that is blank, so allow it above the symbol.
		*/
		int char_w = Get_Char_Width(SmallScoreFontPtr, groupchar);
		int char_y = Get_Char_Y(SmallScoreFontPtr, groupchar);
		int char_h = Get_Char_Height(SmallScoreFontPtr, groupchar, false) + char_y;

		/*
		**	Calculate ends, accounting for extra shadow drawing pixels.
		*/
		int group_x_end = group_x + char_w + 1;
		int group_y_end = group_y + char_h + 1;
		
		/*
		**	Only draw the number if it guaranteed not to overlap any edges.
		*/
		if (char_w > 0 && char_h > 0 && group_x >= 0 && group_y + char_y >= 0 && group_x_end <= frmw && group_y_end <= frmh) {
			group_x += frmx;
			group_y += frmy;

			char textBuffer[2];
			textBuffer[0] = groupchar;
			textBuffer[1] = 0;

			/*
			**	Drop shadow: right, down, and right-down.
			*/
			Fancy_Text_Print(&textBuffer[0], group_x + 1, group_y + 0, BLACK, TBLACK, TPF_SM_SCORE_GRAD|TPF_FULLFILL);
			Fancy_Text_Print(&textBuffer[0], group_x + 0, group_y + 1, BLACK, TBLACK, TPF_SM_SCORE_GRAD|TPF_FULLFILL);
			Fancy_Text_Print(&textBuffer[0], group_x + 1, group_y + 1, BLACK, TBLACK, TPF_SM_SCORE_GRAD|TPF_FULLFILL);

			/*
			**	Paint real text.
			*/
			Fancy_Text_Print(&textBuffer[0], group_x + 0, group_y + 0, WHITE, TBLACK, TPF_SM_SCORE_GRAD|TPF_FULLFILL);
		}
	}
}


/***********************************************************************************************
 * TechnoClass::Find_Docking_Bay -- Searches for a close docking bay.                          *
 *                                                                                             *
 *    This routine will be used to find a building that can serve as a docking bay. The        *
 *    closest building that qualifies will be returned. If no building could be found then     *
 *    return with NULL.                                                                        *
 *                                                                                             *
 * INPUT:   b  -- The structure type to look for.                                              *
 *                                                                                             *
 *          leader   -- Prefer buildings marked as Leader in this search.                      *
 *                                                                                             *
 *          friendly -- Allow searching for allied buildings as well.                          *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the building that can serve as the best docking bay.     *
 *                                                                                             *
 * WARNINGS:   This routine might return NULL even if there are buildings of the specified     *
 *             type available. This is the case when the building(s) are currently busy and    *
 *             cannot serve as a docking bay at the moment.                                    *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/18/1995 JLB : Created.                                                                 *
 *   08/13/1995 JLB : Recognizes the "IsLeader" method of building preference.                 *
 *=============================================================================================*/
BuildingClass * TechnoClass::Find_Docking_Bay(StructType b, bool leader, bool friendly) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("BuildingClass * TechnoClass::Find_Docking_Bay(StructType b, bool leader, bool friendly) const");
#endif
	/*
	**	First check to see if there are ANY buildings of the specified
	**	type in this house's inventory. If not, then don't bother to scan
	**	for one.
	*/
	if (!(House->BScan & (1L << b))) {
		return NULL;
	}

	BuildingClass * best = NULL;
	int bestval = -1;

	/*
	**	Loop through all the buildings and find the one that matches the specification
	**	and is willing to dock with this object.
	*/
	for (int index = 0; index < Buildings.Count(); index++) {
		BuildingClass * building = Buildings.Ptr(index);

		/*
		**	Check to see if the building qualifies (preliminary scan).
		*/
		if (building &&
			(friendly ? building->House->Is_Ally(this) : building->House == House) &&
			!building->IsInLimbo &&
			*building == b &&
			((TechnoClass *)this)->Transmit_Message(RADIO_CAN_LOAD, building) == RADIO_ROGER) {
			// Nyerguds's C&C Patch Project v1.04: Prefer C17 docking with the Primary building.
			// If there is a building marked as leader, and leader search is preferred, return that one.
			if (leader && building->IsLeader) {
				return(building);
			}
			/*
			**	If the building qualifies and this building is better than the
			**	last qualifying building (as rated by distance), then record
			**	this building and keep scanning.
			*/
			if (bestval == -1 || Distance(building) < bestval) {
				best = building;
				bestval = Distance(building);
			}
		}
	}
	return(best);
}


/***********************************************************************************************
 * TechnoClass::Find_Exit_Cell -- Finds an appropriate exit cell for this object.              *
 *                                                                                             *
 *    This routine is called when an object would like to exit from this (presumed) transport. *
 *    A suitable cell should be returned by this routine. The specified object will probably   *
 *    be unloaded at that cell.                                                                *
 *                                                                                             *
 * INPUT:   techno   -- Pointer to the object that would like to unload. This is used to       *
 *                      determine suitability for placement.                                   *
 *                                                                                             *
 * OUTPUT:  Returns with the cell that is recommended for object exit.                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/12/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
CELL TechnoClass::Find_Exit_Cell(TechnoClass const * ) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("CELL TechnoClass::Find_Exit_Cell(TechnoClass const * ) const");
#endif
	return(Coord_Cell(Docking_Coord()));
}


/***********************************************************************************************
 * TechnoClass::Refund_Amount -- Returns with the money to refund if this object is sold.      *
 *                                                                                             *
 *    This routine is used by the selling back mechanism in order to credit the owning house   *
 *    with some refund credits. The value returned is the credits to refund to the owner.      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the credits to refund to the owner.                                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/13/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int TechnoClass::Refund_Amount(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int TechnoClass::Refund_Amount(void) const");
#endif
	int cost = Techno_Type_Class()->Raw_Cost();

	/*
	**	If the object is carrying Tiberium directly (i.e., the harvester), then
	**	account for the credits of the load.
	*/
	// Nyerguds's C&C Patch Project v1.04: Fixed tiberium value dividing twice on Harvester sale.
	cost += Fixed_To_Cardinal(UnitTypeClass::FULL_LOAD_CREDITS, Tiberium_Load());

	if (House->IsHuman) {
		cost /= 2;
	}
	return(cost);
}
