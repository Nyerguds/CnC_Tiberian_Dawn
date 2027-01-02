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

/* $Header:   F:\projects\c&c\vcs\code\building.cpv   2.13   02 Aug 1995 17:00:14   JOE_BOSTIC  $ */
/***********************************************************************************************
 ***             C O N F I D E N T I A L  ---  W E S T W O O D   S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : BUILDING.CPP                                                 *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : September 10, 1993                                           *
 *                                                                                             *
 *                  Last Update : August 20, 1995 [JLB]                                        *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   BuildingClass::AI -- Handles non-graphic AI processing for buildings.                     *
 *   BuildingClass::Active_Click_With -- Handles cell selection for buildings.                 *
 *   BuildingClass::As_Target -- Convert the building into a target value.                     *
 *   BuildingClass::Assign_Target -- Assigns a target to the building.                         *
 *   BuildingClass::Begin_Mode -- Begins an animation mode for the building.                   *
 *   BuildingClass::BuildingClass -- Constructor for buildings.                                *
 *   BuildingClass::Can_Demolish -- Can the player demolish (sell back) the building?          *
 *   BuildingClass::Can_Enter_Cell -- Determines if building can be placed down.               *
 *   BuildingClass::Can_Fire -- Determines if this building can fire.                          *
 *   BuildingClass::Captured -- Captures the building.                                         *
 *   BuildingClass::Center_Coord -- Fetches the center coordinate for the building.            *
 *   BuildingClass::Click_With -- Handles clicking on the map while the building is selected.  *
 *   BuildingClass::Crew_Type -- This determines the crew that this object generates.          *
 *   BuildingClass::Death_Announcement -- Announce the death of this building.                 *
 *   BuildingClass::Debug_Dump -- Displays building status to the monochrome screen.           *
 *   BuildingClass::Detach -- Handles target removal from the game system.                     *
 *   BuildingClass::Detach_All -- Possibly abandons production according to factory type.      *
 *   BuildingClass::Draw_It -- Displays the building at the location specified.                *
 *   BuildingClass::Drop_Debris -- Drops rubble when building is destroyed.                    *
 *   BuildingClass::Enter_Idle_Mode -- The building will enter its idle mode.                  *
 *   BuildingClass::Exit_Object -- Initiates an object to leave the building.                  *
 *   BuildingClass::Fire_At -- Fires weapon at specified target.                               *
 *   BuildingClass::Fire_Coord -- Calculates the coordinate that projectile would appear.      *
 *   BuildingClass::Fire_Direction -- Fetches the direction of firing.                         *
 *   BuildingClass::Fire_Out -- Handles when attached animation expires.                       *
 *   BuildingClass::Flush_For_Placement -- Handles clearing a zone for object placement.       *
 *   BuildingClass::Grand_Opening -- Handles construction completed special operations.        *
 *   BuildingClass::Greatest_Threat -- Searches for target that building can fire upon.        *
 *   BuildingClass::Init -- Initialize the building system to an empty null state.             *
 *   BuildingClass::Limbo -- Handles power adjustment as building goes into limbo.             *
 *   BuildingClass::Look -- Reveal map around building.                                        *
 *   BuildingClass::Mark -- Building interface to map rendering system.                        *
 *   BuildingClass::Mission_Attack -- Handles attack mission for building.                     *
 *   BuildingClass::Mission_Construction -- Handles mission construction.                      *
 *   BuildingClass::Mission_Deconstruction -- Handles building deconstruction.                 *
 *   BuildingClass::Mission_Guard -- Handles guard mission for combat buildings.               *
 *   BuildingClass::Mission_Harvest -- Handles refinery unloading harvesters.                  *
 *   BuildingClass::Mission_Missile -- State machine for nuclear missile launch.               *
 *   BuildingClass::Mission_Repair -- Handles the repair (active) state for building.          *
 *   BuildingClass::Mission_Unload -- Handles the unload mission for a building.               *
 *   BuildingClass::Pip_Count -- Determines "full" pips to display for building.               *
 *   BuildingClass::Power_Output -- Fetches the current power output from this building.       *
 *   BuildingClass::Read_INI -- Reads buildings from INI file.                                 *
 *   BuildingClass::Receive_Message -- Handle an incoming message to the building.             *
 *   BuildingClass::Refund_Amount -- Fetches the refund amount if building is sold.            *
 *   BuildingClass::Remap_Table -- Fetches the remap table to use for this building.           *
 *   BuildingClass::Repair -- Initiates or terminates the repair process.                      *
 *   BuildingClass::Revealed -- Reveals the building to the specified house.                   *
 *   BuildingClass::Sell_Back -- Controls the sell back (demolish) operation.                  *
 *   BuildingClass::Sort_Y -- Returns the building coordinate used for sorting.                *
 *   BuildingClass::Take_Damage -- Inflicts damage points upon a building.                     *
 *   BuildingClass::Toggle_Primary -- Toggles the primary factory state.                       *
 *   BuildingClass::Unlimbo -- Removes a building from limbo state.                            *
 *   BuildingClass::Update_Buildables -- Informs sidebar of additional construction options.   *
 *   BuildingClass::Update_Specials -- removes computer specials for lost bld                  *
 *   BuildingClass::What_Action -- Determines action to perform if click on specified object.  *
 *   BuildingClass::What_Action -- Determines what action will occur.                          *
 *   BuildingClass::Write_INI -- Writes all building data to an INI file.                      *
 *   BuildingClass::delete -- Deallocates building object.                                     *
 *   BuildingClass::new -- Allocates a building object from building pool.                     *
 *   BuildingClass::~BuildingClass -- Destructor for building type objects.                    *
 *   BuildingClass::Validate -- validates building pointer                                     *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include	"function.h"


enum SAMState {
//	SAM_NONE=-1,                // Used for non SAM site buildings.
	SAM_UNDERGROUND,            // Launcher is underground and awaiting orders.
	SAM_RISING,                 // Doors open and launcher rises to normal locked down position.
	SAM_READY,                  // Launcher can be facing any direction tracking targets.
	SAM_FIRING,                 // Stationary while missile is being fired.
	SAM_SEEKING,                // State in which the SAM Site looks for a new target.
#ifdef NYERPATCH_OBSOLETE
	SAM_READY2,                 // Launcher can be facing any direction tracking targets.
	SAM_FIRING2,                // Stationary while missile is being fired.
#endif
	SAM_LOCKING,                // Rotating to locked position in preparation for lowering.
	SAM_WAITING,                // Ready to lower but scanning for targets to empty its ammo at.
	SAM_LOWERING,               // Launcher is lowering into the ground.
};


// Nyerguds's C&C Patch Project v1.04: Replaced dimension-based center with calculation.
// This is replaced by the BuildingTypeClass::Valid_Target_Center function.
#ifdef NYERPATCH_OBSOLETE
/***************************************************************************
**	Center of building offset table.
*/
COORDINATE const BuildingClass::CenterOffset[BSIZE_COUNT] = {
	0x00800080L, // 1x1
	0x008000FFL, // 2x1
	0x00FF0080L, // 1x2
	0x00FF00FFL, // 2x2
	0x018000FFL, // 2x3
	0x00FF0180L, // 3x2
	0x01800180L, // 3x3
	0x00FF0200L, // 4x2
	0x02800280L, // 5x5
};
#endif

/*
** This contains the value of the Virtual Function Table Pointer
*/
void * BuildingClass::VTable;


/***********************************************************************************************
 * BuildingClass::Validate -- validates building pointer                                       *
 *                                                                                             *
 * INPUT:                                                                                      *
 *    none.                                                                                    *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *    1 = ok, 0 = error                                                                        *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *    none.                                                                                    *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/09/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
#ifdef CHEAT_KEYS
int BuildingClass::Validate(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Validate(void) const");
#endif
	int num;

	num = Buildings.ID(this);
	if (num < 0 || num >= BUILDING_MAX) {
		Validate_Error("BUILDING");
		return (0);
	}
	else
		return (1);
}
#else
#define	Validate()
#endif


/***********************************************************************************************
 * BuildingClass::Receive_Message -- Handle an incoming message to the building.               *
 *                                                                                             *
 *    This routine handles an incoming message to the building. Messages regulate the          *
 *    various cooperative ventures between buildings and units. This might include such        *
 *    actions as coordinating the construction yard animation with the actual building's       *
 *    construction animation.                                                                  *
 *                                                                                             *
 * INPUT:   from     -- The originator of the message received.                                *
 *                                                                                             *
 *          message  -- The radio message received.                                            *
 *                                                                                             *
 *          param    -- Reference to an optional parameter that might be used to return        *
 *                      extra information to the message originator.                           *
 *                                                                                             *
 * OUTPUT:  Returns with the response to the message (typically, this is just RADIO_OK).       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/09/1994 JLB : Created.                                                                 *
 *   06/26/1995 JLB : Forces refinery load anim to start immediately.                          *
 *   08/13/1995 JLB : Uses ScenarioInit for special loose "CAN_LOAD" check.                    *
 *=============================================================================================*/
RadioMessageType BuildingClass::Receive_Message(RadioClass * from, RadioMessageType message, long & param)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("RadioMessageType BuildingClass::Receive_Message(RadioClass * from, RadioMessageType message, long & param)");
#endif
	Validate();
	switch (message) {

		/*
		**	This message is received as a request to attach/load/dock with this building.
		**	Verify that this is allowed and return the appropriate response.
		*/
		case RADIO_CAN_LOAD:
			TechnoClass::Receive_Message(from, message, param);
			if (BState == BSTATE_CONSTRUCTION || (!ScenarioInit && In_Radio_Contact())) return(RADIO_NEGATIVE);
			switch (Class->Type) {
				case STRUCT_AIRSTRIP:
					if (from->What_Am_I() == RTTI_AIRCRAFT && *((AircraftClass const *)from) == AIRCRAFT_CARGO) {
						return(RADIO_ROGER);
					}
					break;

				case STRUCT_HELIPAD:
					if (from->What_Am_I() == RTTI_AIRCRAFT && !((AircraftClass const *)from)->Class->IsFixedWing) {
						return(RADIO_ROGER);
					}
					break;

				case STRUCT_REPAIR:
					if (from->What_Am_I() == RTTI_UNIT || from->What_Am_I() == RTTI_AIRCRAFT) {
						const TechnoClass * techno = (const TechnoClass *)from;
						if (techno->Techno_Type_Class()->IsRepairable){
							return(RADIO_ROGER);
						}
					}
					return(RADIO_NEGATIVE);

				case STRUCT_REFINERY:
					if (from->What_Am_I() == RTTI_UNIT &&
						*((UnitClass *)from) == UNIT_HARVESTER &&
						(ScenarioInit || !Is_Something_Attached())) {

						return(RADIO_ROGER);
					}
					break;

				default:
					break;
			}
			return(RADIO_NEGATIVE);

		/*
		**	This message is received when the object has attached itself to this
		**	building.
		*/
		case RADIO_IM_IN:
			if (Mission == MISSION_DECONSTRUCTION) {
				return(RADIO_NEGATIVE);
			}
			switch (Class->Type) {
				case STRUCT_REPAIR:
					IsReadyToCommence = true;
					Assign_Mission(MISSION_REPAIR);
					from->Assign_Mission(MISSION_SLEEP);
					return(RADIO_ROGER);

				case STRUCT_HELIPAD:
					Assign_Mission(MISSION_REPAIR);
					from->Assign_Mission(MISSION_SLEEP);
					return(RADIO_ROGER);

				case STRUCT_REFINERY:
					ScenarioInit++;
					Begin_Mode(BSTATE_ACTIVE);
					ScenarioInit--;
					Mark(MARK_CHANGE);
					Assign_Mission(MISSION_HARVEST);
					return(RADIO_ATTACH);
			}
			break;

		/*
		**	Docking maneuver maintenance message. See if new order should be given to the
		**	unit trying to dock.
		*/
		case RADIO_DOCKING:
			TechnoClass::Receive_Message(from, message, param);

			/*
			**	When in radio contact for loading, the refinery starts
			**	flashing the lights.
			*/
			if (*this == STRUCT_REFINERY && BState != BSTATE_FULL) {
				Begin_Mode(BSTATE_FULL);
			}

			if (Transmit_Message(RADIO_NEED_TO_MOVE, from) == RADIO_ROGER) {
				if (*this == STRUCT_HELIPAD) {
					param = As_Target();
				} else {
					if (*this == STRUCT_REPAIR) {
						Transmit_Message(RADIO_TETHER);
						param = ::As_Target(Coord_Cell(Center_Coord()));
					} else {
						param = ::As_Target(Coord_Cell(Adjacent_Cell(Center_Coord(), DIR_SW)));
					}
				}

				/*
				**	Tell the harvester to move to the docking pad of the refinery.
				*/
				if (Transmit_Message(RADIO_MOVE_HERE, param, from) == RADIO_YEA_NOW_WHAT) {

					/*
					**	Since the harvester is already there, tell it to begin the backup
					**	procedure now. If it can't, then tell it to get outta here.
					*/
					Transmit_Message(RADIO_TETHER);
					if (*this == STRUCT_REFINERY && Transmit_Message(RADIO_BACKUP_NOW, from) != RADIO_ROGER) {
						from->Scatter(NULL, true);
					}
				}
			}
			return(RADIO_ROGER);

		/*
		**	If a transport or harvester is requesting permission to head toward, dock
		**	and load/unload, check to make sure that this is allowed given the current
		**	state of the building.
		*/
		case RADIO_ARE_REFINERY:
			if (Is_Something_Attached() || In_Radio_Contact() || IsInLimbo || House->Class->House != from->Owner() || (*this != STRUCT_REFINERY/* && *this != STRUCT_REPAIR*/)) {
				return(RADIO_NEGATIVE);
			}
			return(RADIO_ROGER);

		/*
		**	Someone is telling us that it is starting construction. This should only
		**	occur if this is a construction yard and a building was just placed on
		**	the map.
		*/
		case RADIO_BUILDING:
			Assign_Mission(MISSION_REPAIR);
			TechnoClass::Receive_Message(from, message, param);
			return(RADIO_ROGER);

		/*
		**	Someone is telling us that they have finished construction. This should
		**	only occur if this is a construction yard and the building that was being
		**	constructed has finished. In this case, stop the construction yard
		**	animation.
		*/
		case RADIO_COMPLETE:
			if (Mission != MISSION_DECONSTRUCTION) {
				Assign_Mission(MISSION_GUARD);
			}
			TechnoClass::Receive_Message(from, message, param);
			return(RADIO_ROGER);

		/*
		**	This message may occur unexpectedly if the unit in contact with this
		**	building is suddenly destroyed. Handle any cleanup necessary. For example,
		**	a construction yard should stop its construction animation in this case.
		*/
		case RADIO_OVER_OUT:
			Begin_Mode(BSTATE_IDLE);
			TechnoClass::Receive_Message(from, message, param);
			return(RADIO_ROGER);

		/*
		**	This message is received when an object has completely left
		** building. Sometimes special cleanup action is required when
		**	this event occurs.
		*/
		case RADIO_UNLOADED:
			if (*this == STRUCT_REPAIR) {
				if (Distance(from) < 0x0180) {
					return(RADIO_ROGER);
				}
			}
			TechnoClass::Receive_Message(from, message, param);
			if (*this == STRUCT_WEAP || *this == STRUCT_AIRSTRIP || *this == STRUCT_REPAIR) return(RADIO_RUN_AWAY);
			return(RADIO_ROGER);
	}

	/*
	**	Pass along the message to the default message handler in the radio itself.
	*/
	return(TechnoClass::Receive_Message(from, message, param));
}


#ifdef CHEAT_KEYS
/***********************************************************************************************
 * BuildingClass::Debug_Dump -- Displays building status to the monochrome screen.             *
 *                                                                                             *
 *    This utility function will output the current status of the building class to the        *
 *    monochrome screen. It is through this data that bugs may be fixed or detected.           *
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
void BuildingClass::Debug_Dump(MonoClass *mono) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Debug_Dump(MonoClass *mono) const");
#endif
	Validate();
	mono->Set_Cursor(0, 0);
	mono->Print(
		"ÚName:ÄÄÄÄÄÄÄÄÄÄÄÄÄÄÂMission:ÄÄÄÂTarCom:ÂÄÄÄÄÄÄÄÂRadio:ÂCoord:ÄÄÂÄÄÄÄÄÄÄÄÂSt:Ä¿\n"
		"³                   ³           ³       ³       ³      ³        ³        ³    ³\n"
		"ÃÄÄÄÄÄÄÄÄÄÄÄÄÄÄÂNÂYÂHealth:ÄÂÄÄÄÁÄÂTurret:ÂÄÄÄÄÄÁÂÄBuilding:ÄÄÂCargo:ÄÄÄÄÁÄÄÄÄ´\n"
		"³Active........³ ³ ³        ³     ³       ³      ³            ³               ³\n"
		"³Limbo.........³ ³ ÃÄÄÄÄÄÄÄÄÁÄÄÄÄÄÁÄÄÄÄÄÄÄÁÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄ´\n"
		"³Owned.........³ ³ ³Last Message:                                             ³\n"
		"³Discovered....³ ³ ÃTimer:ÂArm:ÂÄÄÄÄÄÄÂTiberium:ÂFlash:ÂStage:ÂÄÄÄÄÄÄÄÄÄÄÄÄÄÄÄÙ\n"
		"³Selected......³ ³ ³      ³    ³      ³         ³      ³      ³                \n"
		"³Teathered.....³ ³ ÃÄÄÄÄÄÄÁÄÄÄÄÁÄÄÄÄÄÄÁÄÄÄÄÄÄÄÄÄÁÄÄÄÄÄÄÁÄÄÄÄÄÄÙ                \n"
		"³Locked on Map.³ ³ ³                                                           \n"
		"³Is A Loaner...³ ³ ³                                                           \n"
		"³              ³ ³ ³                                                           \n"
		"³              ³ ³ ³                                                           \n"
		"³              ³ ³ ³                                                           \n"
		"³Repairing.....³ ³ ³                                                           \n"
		"³              ³ ³ ³                                                           \n"
		"³              ³ ³ ³                                                           \n"
		"³Recoiling.....³ ³ ³                                                           \n"
		"³To Display....³ ³ ³                                                           \n"
		"ÀÄÄÄÄÄÄÄÄÄÄÄÄÄÄÁÄÁÄÙ                                                           \n");
	mono->Set_Cursor(1, 1);mono->Printf("%s:%s", House->Class->IniName, Class->IniName);
	mono->Set_Cursor(35, 3);mono->Printf("%02X:%02X", PrimaryFacing.Current(), PrimaryFacing.Desired());
	mono->Set_Cursor(50, 3);
	if (Factory) {
		mono->Printf(Factory->Get_Object()->Class_Of().IniName);
		mono->Printf(" ");
		mono->Printf("%d%%", Factory->Completion());
	} else {
		mono->Printf("(empty)");
	}

	mono->Text_Print("X", 16 + (IsRepairing?2:0), 14);
//	mono->Set_Cursor(44, 3);mono->Printf("%d", SAM);
	mono->Set_Cursor(34, 1);mono->Printf("%04X", TarCom);
	mono->Set_Cursor(28, 7);mono->Printf("%2d", Arm);

	TechnoClass::Debug_Dump(mono);
}
#endif


/***********************************************************************************************
 * BuildingClass::Draw_It -- Displays the building at the location specified.                  *
 *                                                                                             *
 *    This is the low level graphic routine that displays the building at the location         *
 *    specified.                                                                               *
 *                                                                                             *
 * INPUT:   x,y   -- The coordinate to draw the building at.                                   *
 *                                                                                             *
 *          window   -- The clipping window to use.                                            *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/20/1994 JLB : Created.                                                                 *
 *   06/27/1994 JLB : Takes a clipping window parameter.                                       *
 *   07/06/1995 JLB : Handles damaged silos correctly.                                         *
 *=============================================================================================*/
void BuildingClass::Draw_It(int x, int y, WindowNumberType window)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Draw_It(int x, int y, WindowNumberType window)");
#endif
	Validate();


	// Nyerguds's C&C Patch Project v1.04: Map editor preview draws walls as overlay.
	// Do not render walls as building, ever. They are placed down as overlay.
	if (Class->IsWall) return;

	void const * shapefile;	// Pointer to loaded shape file.
	int shapenum;

	shapenum = Fetch_Stage();

	/*
	**	The shape file to use for rendering depends on whether the building
	**	is undergoing construction or not.
	*/
	if (BState == BSTATE_CONSTRUCTION) {
		shapefile = Class->Get_Buildup_Data();

		/*
		**	If the building is deconstructing, then the display frame progresses
		**	from the end to the beginning. Reverse the shape number accordingly.
		*/
		if (Mission == MISSION_DECONSTRUCTION) {
			shapenum = (Class->Anims[BState].Start+Class->Anims[BState].Count-1)-shapenum;
		}

	} else {

		shapefile = Class->Get_Image_Data();

		/*
		**	The obelisk has a stage value than can be overridden by
		**	its current state.
		*/
		if (*this == STRUCT_OBELISK) {
			if (IsCharged) {
				shapenum = 3;
			} else {
				if (IsCharging) {
					shapenum = Fetch_Stage();
				} else {
					shapenum = 0;
				}
			}
		}

		/*
		**	Buildings that contain a turret handle their shape determination
		**	differently than normal buildings. They need to take into consideration
		**	the direction the turret is facing.
		*/
		if (Class->IsTurretEquipped) {
			shapenum = UnitClass::BodyShape[Facing_To_32(PrimaryFacing.Current())];

			if (*this == STRUCT_SAM) {

				/*
				**	SAM sites that are free to rotate fetch their animation frame
				**	from the building's turret facing. All other animation stages
				**	fetch their frame from the embedded animation sequencer.
				*/
				if (Status == SAM_READY || Status == SAM_FIRING || Status == SAM_SEEKING || Status == SAM_LOCKING || Status == SAM_WAITING) {
					shapenum += 16;
				} else {
					shapenum = Fetch_Stage();
				}
			} else {
				if (IsInRecoilState && !Options.NoTurretRecoil) {
					shapenum += 32;
				}
			}
			if (Health_Ratio() < 0x0080) {
				shapenum += 64;
			}
		} else {

			/*
			**	If it has only one point of strength left, it is shown in the
			**	worst state possible.
			*/
			if (Strength <= 1) {
				shapenum = Get_Build_Frame_Count(shapefile)-1;
			} else {

				if (*this == STRUCT_WEAP) {
					shapenum = 0;
					if (Health_Ratio() < 0x0080) {
						shapenum = 1;
					}

				} else {

					/*
					**	Special render stage for silos. The stage is dependent on the current
					**	Tiberium collected as it relates to Tiberium capacity.
					*/
					if (*this == STRUCT_STORAGE) {
						int level = 0;
						if (House->Capacity) {
							level = (House->Tiberium * 5) / House->Capacity;
						}
//						int level = Fixed_To_Cardinal(4, Cardinal_To_Fixed(House->Capacity, House->Tiberium));

						shapenum += Bound(level, 0, 4);
						if (Health_Ratio() < 0x0080) {
							shapenum += 5;
						}

					} else {

						if (Health_Ratio() < 0x0080) {

							/*
							**	Special damage stage for pump.
							*/
							if (!Class->IsSimpleDamage) {
								int last1 = Class->Anims[BSTATE_IDLE].Start + Class->Anims[BSTATE_IDLE].Count;
								int last2 = Class->Anims[BSTATE_ACTIVE].Start + Class->Anims[BSTATE_ACTIVE].Count;
								int largest = MAX(last1, last2);
								last2 = Class->Anims[BSTATE_AUX1].Start + Class->Anims[BSTATE_AUX1].Count;
								largest = MAX(largest, last2);
								last2 = Class->Anims[BSTATE_AUX2].Start + Class->Anims[BSTATE_AUX2].Count;
								largest = MAX(largest, last2);

								shapenum += largest;
							} else {

								/*
								**	Presume that the damage stage is the end frame.
								*/
								 // Nyerguds's TUC Quick Fix Patch v1.02: damagestates
								 // Use halfway frame, int-dividing off the collapse frame remainder.
								shapenum = Get_Build_Frame_Count(shapefile) / 2;
							}
						}
					}
				}
			}
		}
	}

	/*
	**	Actually draw the building shape.
	*/
	IsTheaterShape = Class->IsTheater && BState != BSTATE_CONSTRUCTION && Class->Image_Is_Theater_Shape();
	Techno_Draw_Object(shapefile, shapenum, x, y, window);
	IsTheaterShape = false;

	int selecty = y;
	// Migrated from TechnoClass::Draw_It
	if (*this == STRUCT_BARRACKS) {
		selecty -= 5;
	}
	/*
	** Patch for adding overlay onto weapon factory.  Only add the overlay if
	** the building has more than 1 hp.  Also, if the building's in radio
	** contact, he must be unloading a constructed vehicle, so draw that
	** vehicle before drawing the overlay.
	*/
	if (BState != BSTATE_CONSTRUCTION) {

		/*
		**	A Tethered object is always rendered AFTER the building.
		*/
		if (IsTethered && In_Radio_Contact() && !Contact_With_Whom()->IsInLimbo) {
			Contact_With_Whom()->Render(true);
		}

		/*
		**	Draw the weapon factory custom overlay graphic.
		*/
		if (*this == STRUCT_WEAP && Strength > 1) {
			shapenum = Door_Stage();
			if (Health_Ratio() < 0x0080) shapenum += 10;
			Techno_Draw_Object(WarFactoryOverlay, shapenum, x, y, window);
		}

		if (Special.IsGlobalSpyGlass || (Special.IsSpyGlass && IsSelected) && GameToPlay == GAME_NORMAL)
		{
			Draw_Production(x, selecty, window);
		}

		/*
		**	Draw any repair feedback graphic required.
		*/
		if (IsRepairing && IsWrenchVisible) {
			CC_Draw_Shape(ObjectTypeClass::SelectShapes, SELECT_WRENCH, x, y, window, SHAPE_CENTER|SHAPE_WIN_REL);
		}
	}
	TechnoClass::Draw_It(x, selecty, window);
}


/***********************************************************************************************
 * BuildingClass::Draw_Production -- Displays what this building is currently producing.       *
 *                                                                                             *
 *    This paints an icon over the current building graphics indicating what it is currently   *
 *    building.                                                                                *
 *    BuildingClass::Draw_Production - Created for Nyerguds's C&C Patch Project v1.04.         *
 *                                                                                             *
 * INPUT:   x,y   -- The coordinate to draw the building at.                                   *
 *                                                                                             *
 *          window   -- The clipping window to use.                                            *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/14/2026 MM  : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Draw_Production(int x, int y, WindowNumberType window) {
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Draw_Production(int x, int y, WindowNumberType window)");
#endif
	FactoryClass * fact = Get_Producing_Factory();

	/*
	**	Check if anything is actually being built.
	*/
	if (!fact || !fact->Get_Object()) {
		return;
	}

	TechnoClass * prod = fact->Get_Object();
	TechnoTypeClass const * prodtype = prod->Techno_Type_Class();
	void const * shapefile = prodtype->Get_Spy_Cameo_Data();
	if (!shapefile) {
		return;
	}

	/*
	**	Draw cameo. For infantry, this isn't remapped.
	*/
	IsTheaterShape = prodtype->Spy_Cameo_Is_Theater_Shape();
	int w = Get_Build_Frame_Width(shapefile);
	int h = Get_Build_Frame_Height(shapefile);
	void const * remap = NULL;
	remap = prodtype->Spy_Cameo_Remap_Table(prod->House);
	CC_Draw_Shape(shapefile, 0, x, y, window,
		SHAPE_CENTER|SHAPE_WIN_REL | (remap ? SHAPE_FADING : SHAPE_NORMAL), remap);
	IsTheaterShape = false;

	/*
	**	Draw completion bar at the bottom of the cameo.
	*/
	int completion = (w-1) * fact->Completion() / fact->Final();
	GraphicViewPortClass draw_window(	LogicPage->Get_Graphic_Buffer(),
													WindowList[window][WINDOWX] << 3 + LogicPage->Get_XPos(),
													WindowList[window][WINDOWY] + LogicPage->Get_YPos(),
													WindowList[window][WINDOWWIDTH] << 3,
													WindowList[window][WINDOWHEIGHT]);
	int x1 = x - w/2;
	int x2 = x1 + completion;
	int y1 = y + h/2 - 3;
	int y2 = y1 + 2;
	draw_window.Fill_Rect(x1, y1, x2, y2, LTBLUE);
}


/***********************************************************************************************
 * BuildingClass::Get_Producing_Factory -- Retrieves this building's current factory.          *
 *                                                                                             *
 *    This method is used to find the factory that is relevant to the current building's       *
 *    production. For human players, this is their global factory object for the producing     *
 *    type. If the factory is currently idle, or if this building is incapable of producing    *
 *    the object queued up on a human player's factory of this type, this returns NULL.        *
 *    BuildingClass::Get_Producing_Factory - Created for Nyerguds's C&C Patch Project v1.04.   *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  A factory object used for showing the "spy" production overlay.                    *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/14/2026 MM  : Created.                                                                 *
 *=============================================================================================*/
FactoryClass * BuildingClass::Get_Producing_Factory() {
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("FactoryClass * BuildingClass::Get_Producing_Factory()");
#endif
	/*
	**	Get the factory. For computer players this is trivial,
	**	for humans it needs to be looked up.
	*/
	FactoryClass * fact = NULL;
	if (House->IsHuman) {
		int fnum = -1;
		switch (Class->ToBuild) {
			case RTTI_AIRCRAFTTYPE:
				fnum = House->AircraftFactory;
				break;
			case RTTI_INFANTRYTYPE:
				fnum = House->InfantryFactory;
				break;
			case RTTI_UNITTYPE:
				fnum = House->UnitFactory;
				break;
			case RTTI_BUILDINGTYPE:
				fnum = House->BuildingFactory;
				break;
		}

		/*
		**	Convert the factory number into a real factory pointer.
		*/
		if (fnum != -1) {
			fact = Factories.Raw_Ptr(fnum);
		}
	} else {
		fact = Factory;
	}
	if (fact == NULL || fact->Get_Object() == NULL) {
		return(NULL);
	}

	/*
	**	For human houses, do not display an icon if the construction option
	**	or the building is captured tech, and they don't match.
	*/
	if (House->IsHuman && !((1L << ActLike) & fact->Get_Object()->Techno_Type_Class()->Ownable)) {
		return(NULL);
	}
	return(fact);
}


/***********************************************************************************************
 * BuildingClass::Mark -- Building interface to map rendering system.                          *
 *                                                                                             *
 *    This routine is used to mark the map cells so that when it renders                       *
 *    the underlying icons will also be updated as necessary.                                  *
 *                                                                                             *
 * INPUT:   mark  -- Type of image change (MARK_UP, _DOWN, _CHANGE)                            *
 *             MARK_UP  -- Building is removed.                                                *
 *             MARK_CHANGE -- Building changes shape.                                          *
 *             MARK_DOWN -- Building is added.                                                 *
 *                                                                                             *
 * OUTPUT:  bool; Did the mark operation succeed? Failure could be the result of marking down  *
 *                when the building is already marked down, or visa versa.                     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/31/1994 JLB : Created.                                                                 *
 *   04/15/1994 JLB : Converted to member function.                                            *
 *   04/16/1994 JLB : Added health bar tracking.                                               *
 *   12/23/1994 JLB : Calls low level check before proceeding.                                 *
 *   01/27/1995 JLB : Special road spacer template added.                                      *
 *=============================================================================================*/
bool BuildingClass::Mark(MarkType mark)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool BuildingClass::Mark(MarkType mark)");
#endif
	Validate();
	if (TechnoClass::Mark(mark)) {
		short const *offset = Overlap_List();
		short const *occupy = Occupy_List();
		CELL cell = Coord_Cell(Coord);
		SmudgeType bib;

		switch (mark) {
			case MARK_UP:
				Map.Pick_Up(cell, this);
				if (Class->Bib_And_Offset(bib, cell)) {
					SmudgeClass * smudge = new SmudgeClass(bib);
					if (smudge) {
						smudge->Disown(cell);
						delete smudge;
					}
				}
				break;

			case MARK_DOWN:

				/*
				**	Special wall logic is handled here. A building that is really a wall
				**	gets converted into an overlay wall type when it is placed down. The
				**	actual building object itself is destroyed.
				*/
				if (Class->IsWall) {
					// Nyerguds's C&C Patch Project v1.04: Wall overlay is now looked up by building name.
					// The Overlay<->building link for walls is now always looked up on ini name.
					OverlayType ovl = OverlayTypeClass::From_Name(Class->IniName);
					if (ovl != OVERLAY_NONE) {
						OverlayTypeClass otc = OverlayTypeClass::As_Reference(ovl);
						if (otc.IsWall) {
							new OverlayClass(ovl, cell, House->Class->House);
						}
					}
					Transmit_Message(RADIO_OVER_OUT);
					delete this;

				} else {

					if (Can_Enter_Cell(cell) == MOVE_OK) {

						/*
						**	Determine if a bib is required for this building. If one is, then
						**	create and place it.
						*/
						CELL newcell = cell;
						if (Class->Bib_And_Offset(bib, newcell)) {
							new SmudgeClass(bib, Cell_Coord(newcell), House->Class->House);
						}

						Map.Place_Down(cell, this);
					} else {
						return(false);
					}
				}
				break;

			default:
				Map.Refresh_Cells(cell, offset);
				Map.Refresh_Cells(cell, occupy);
				break;
		}
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * BuildingClass::Fire_At -- Fires weapon at specified target.                                 *
 *                                                                                             *
 *    This routine does the actual firing of a projectile from the                             *
 *    building toward the specified target. Prior to calling this                              *
 *    routine, the building must have rotated into position and acquired                       *
 *    a suitable target.                                                                       *
 *                                                                                             *
 * INPUT:   target   -- The target to fire upon.                                               *
 *                                                                                             *
 *          which    -- Which weapon to use for firing. 0=primary, 1=secondary.                *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the projectile object that was fired. If no projectile   *
 *          could be created or there was some other illegality detected, the return value     *
 *          will be NULL.                                                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   04/16/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
BulletClass * BuildingClass::Fire_At(TARGET target, int which)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("BulletClass * BuildingClass::Fire_At(TARGET target, int which)");
#endif
	Validate();
	BulletClass * bullet;		// Projectile.
	WeaponTypeClass const * weapon = (which == 0) ? &Weapons[Class->Primary] : &Weapons[Class->Secondary];

	bullet = TechnoClass::Fire_At(target, which);
	if (bullet) {

		/*
		**	Flash the muzzle, play sound, and perform any firing animation.
		*/
		// Nyerguds's TUC Quick Fix Patch v1.02: samsite-sound
		Sound_Effect(weapon->Sound, Coord);

		if (*this == STRUCT_SAM) {
			// Nyerguds's C&C Patch Project v1.04: Fixed alignment of SAM Site launch smoke.
			AnimClass *samsmok = new AnimClass((AnimType)(ANIM_SAM_N + Dir_Facing(PrimaryFacing.Current())), Coord_Add(Center_Coord(), XYP_COORD(1, -1)));
			if (samsmok) {
				samsmok->Attach_To(this);
			}
		}
		if (weapon->Anim != ANIM_NONE) {
			AnimType anim = weapon->Anim;
			// Nyerguds's C&C Patch Project v1.04: Made directional animations a specific type.
			// Normally this should always have the north-facing one set, but if not, it does compensate.
			FacingType facing = AnimTypeClass::As_Reference(anim).Facing;
			if (facing != FACING_NONE) {
				DirType direction;
				if (Class->IsTurretEquipped) {
					direction = PrimaryFacing.Current();
				} else {
					direction = Direction(target);
				}
				anim = (AnimType)(anim + (int)Dir_Facing(direction) - (int)facing);
			}
			// Nyerguds's C&C Patch Project v1.04: Draw the laser beam as animation.
			// Feed the target and color values for the laser into the anim.
			// If fire spreads from this animation, this object will be blamed for it.
			new AnimClass(anim, Fire_Coord(which), this, *House, target, 0x7F, 0x7D);
		}
		if (weapon->Fires == BULLET_LASER) {
			IsCharging = false;
			IsCharged = false;
			Set_Stage(0);
			Set_Rate(0);
			Mark(MARK_CHANGE);
		}
	}

	return(bullet);
}


/***********************************************************************************************
 * BuildingClass::AI -- Handles non-graphic AI processing for buildings.                       *
 *                                                                                             *
 *    This function is to handle the AI logic for the building. The graphic logic (facing,     *
 *    firing, and animation) is handled elsewhere.                                             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/31/1994 JLB : Created.                                                                 *
 *   12/26/1994 JLB : Handles production.                                                      *
 *   06/11/1995 JLB : Revamped.                                                                *
 *=============================================================================================*/
void BuildingClass::AI(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::AI(void)");
#endif
	Validate();

	/*
	**	Process building animation state changes. Transition to a following state
	**	if there is one specified and the current animation sequence has expired.
	**	This process must occur before mission AI since the mission AI relies on
	**	the bstate change to occur immediately before the MissionClass::AI.
	*/
	bool stagechange = Graphic_Logic();
	bool toloop = false;

	/*
	**	Always refresh the SAM site if it has an animation change.
	*/
	if (*this == STRUCT_SAM && stagechange) Mark(MARK_CHANGE);

	// If Spyglass is enabled, force a redraw to update the production progress bar.
	if (((IsSelected && Special.IsSpyGlass) || Special.IsGlobalSpyGlass) &&
			!IsInLimbo && BState != BSTATE_CONSTRUCTION && Class->ToBuild != RTTI_NONE
			&& Get_Producing_Factory() != NULL) {
		Mark(MARK_CHANGE_REDRAW);
	}

	if ((!Class->IsTurretEquipped && *this != STRUCT_OBELISK) || Mission == MISSION_CONSTRUCTION || Mission == MISSION_DECONSTRUCTION) {
		if (stagechange) {

			/*
			**	Check for animation end or if special case of MCV deconstructing when it is allowed
			**	to convert back into an MCV.
			*/
			BuildingTypeClass::AnimControlType const * ctrl = Fetch_Anim_Control();

			/*
			**	When the last frame of the current animation sequence is reached, flag that
			**	a new mission may be started. This must occur before the animation actually
			**	loops so that if a mission change does occur, it will have a chance to change
			**	the building graphic before the last frame is replaced by the first frame of
			**	the loop.
			*/
			if (Fetch_Stage() == ctrl->Start+ctrl->Count-1  || (Special.IsMCVDeploy && *this == STRUCT_CONST && Mission == MISSION_DECONSTRUCTION && Fetch_Stage() == (42-19))) {
				IsReadyToCommence = true;
			}

			/*
			**	If the animation advances beyond the last frame, then start the animation
			**	sequence over from the beginning.
			*/
			if (Fetch_Stage() >= ctrl->Start+ctrl->Count) {
				toloop = true;
			}
			Mark(MARK_CHANGE);
		} else {
			if (BState == BSTATE_NONE || Fetch_Rate() == 0) {
				IsReadyToCommence = true;
			}
		}
	}

	/*
	**	If there is a door that is animating, then it might cause this building
	**	to be redrawn. Check for and flag to redraw as necessary.
	*/
	if (Time_To_Redraw()) {
		Clear_Redraw_Flag();
		Mark(MARK_CHANGE);
	}

	/*
	**	The animation sequence has looped. Restart it and flag this loop condition.
	**	This is used to tell the mission system that the animation has completed. It
	**	also signals that now is a good time to act on any pending mission.
	*/
	if (toloop) {
		BuildingTypeClass::AnimControlType const * ctrl = Fetch_Anim_Control();
		if (BState == BSTATE_CONSTRUCTION || BState == BSTATE_IDLE) {
			Set_Rate(Options.Normalize_Delay(ctrl->Rate));
		} else {
			Set_Rate(ctrl->Rate);
		}
		Set_Stage(ctrl->Start);
		Mark(MARK_CHANGE);
	}

	/*
	**	If now is a good time to act on a new mission, then do so. This process occurs
	**	here because some outside event may have requested a mission change for the building.
	**	Such outside requests (player input) must be initiated BEFORE the normal AI process.
	*/
	if (IsReadyToCommence && BState != BSTATE_CONSTRUCTION) {

		/*
		**	Clear the commencement flag ONLY if something actually occured. By acting
		**	this way, a building can set the IsReadyToCommence flag before it goes
		**	to "sleep" knowing that it will wake up as soon as a new mission comes
		**	along.
		*/
		if (Commence()) {
			IsReadyToCommence = false;
		}
	}

	/*
	**	Proceed with normal logic processing. This is where the mission processing
	**	occurs. This call must be located after the animation sequence makes the
	**	transition to the next frame (see above) in order for the mission logic to
	**	act at the exact moment of graphic transition BEFORE it has a chance to
	**	be displayed.
	*/
	TechnoClass::AI();

	/*
	**	If now is a good time to act on a new mission, then do so. This occurs here because
	**	some AI event may have requested a mission change (usually from another mission
	**	state machine). This must occur here before it has a chance to render.
	*/
	if (IsReadyToCommence) {

		/*
		**	Clear the commencement flag ONLY if something actually occured. By acting
		**	this way, a building can set the IsReadyToCommence flag before it goes
		**	to "sleep" knowing that it will wake up as soon as a new mission comes
		**	along.
		*/
		if (Commence()) {
			IsReadyToCommence = false;
		}
	}

	/*
	**	If a change of animation was requested, then make the change
	**	now. The building animation system acts independently but subordinate
	**	to the mission state machine system. By performing the animation change-up
	**	here, the mission AI system is ensured of immediate visual effect when it
	**	decides to change the animation state of the building.
	*/
	if (QueueBState != BSTATE_NONE) {
		if (BState != QueueBState) {
			BState = QueueBState;
			BuildingTypeClass::AnimControlType const * ctrl = Fetch_Anim_Control();
			if (BState == BSTATE_CONSTRUCTION || BState == BSTATE_IDLE) {
				Set_Rate(Options.Normalize_Delay(ctrl->Rate));
			} else {
				Set_Rate(ctrl->Rate);
			}
			Set_Stage(ctrl->Start);
		}
		QueueBState = BSTATE_NONE;
	}

	/*
	**	If the building's strength has changed, then update the power
	**	accordingly.
	*/
	if (Strength != LastStrength) {
		int oldpower = Power_Output();
		LastStrength = Strength;
		int newpower = Power_Output();
		House->Adjust_Power(newpower - oldpower);
	}

	/*
	**	Check to see if the destruction countdown timer is active. If so, then decrement it.
	**	When this timer reaches zero, the building is removed from the map. All the explosions
	**	are presumed to be in progress at this time.
	*/
	if (!Strength) {
		if (CountDown.Expired()) {
			Limbo();
			// Seems the survivors only retaliate against a specific target if it was sabotaged
			// by a Commando. Normal death origin does not get stored in WhomToRepay.
			Drop_Debris(WhomToRepay);

			// Nyerguds's C&C Patch Project v1.04: Fix "Unable to build more" logic.
			// If heap is in overflow state, this removal will fix that.
			bool was_overflow = TechnoTypeClass::Is_Heap_Full(RTTI_BUILDING);
			delete this;
			if (was_overflow) {
				Map.Column[Map.Which_Column(RTTI_BUILDING)].Flag_To_Redraw();
			}

			// Nyerguds's C&C Patch Project v1.04: Recheck placement check on destruction.
			// Reset building placement proximity check since something has vanished from the map.
			// This is already repeated on actual placement, but this updates the visual grid.
			Map.Recheck_Placement();
		}
		return;
	}

	/*
	**	Obelisk charging logic.
	*/
	if (*this == STRUCT_OBELISK && BState != BSTATE_CONSTRUCTION) {
		if (Target_Legal(TarCom) && House->Power_Fraction() >= 0x0100) {
			if (!IsCharged) {
				if (IsCharging) {
					if (stagechange) {
						Mark(MARK_CHANGE);
						if (Fetch_Stage() >= 4) {
							IsCharged = true;
							IsCharging = false;
							Set_Rate(0);
						}
					}
				} else {
					IsCharged = false;
					IsCharging = true;
					Set_Stage(0);
					Set_Rate(OBELISK_ANIMATION_RATE);
					Sound_Effect(VOC_LASER_POWER, Coord);
				}
			}
		} else {
			if (IsCharging || IsCharged) {
				Mark(MARK_CHANGE);
				IsCharging = false;
				IsCharged = false;
				Set_Stage(0);
				Set_Rate(0);
			}
		}
	}

	/*
	**	Handle any repair process that may be going on.
	*/
	if (IsRepairing) {
		if ((Frame % 15) == 0) {
			IsWrenchVisible = (IsWrenchVisible == false);
			Mark(MARK_CHANGE);
			int cost = Class->Repair_Cost();
			int step = Class->Repair_Step();

			/*
			**	Check for and expend any necessary monies to continue the repair.
			*/
			if (House->Available_Money() >= cost) {
				House->Spend_Money(cost);
				Strength += step;
				int max = Class->MaxStrength;
				if (Strength >= max) {
					Strength = max;
					IsRepairing = false;
				}
				// Nyerguds's C&C Patch Project v1.04: Allow oil derricks to stop their flame.
				// Normally never used, since it's not set as repairable, but can be useful for modding.
				if (*this == STRUCT_PUMP && Strength >= (max >> 1)) {
					Flame_Out();
				}
			} else {
				IsRepairing = false;
			}
		}
	}

	/*
	**	Handle any production tied to this building. Only computer controlled buildings have
	**	production attached to the building itself. The player uses the sidebar interface for
	**	all production control.
	*/
	bool factoryfail = false;
	if (Factory && Factory->Has_Completed() && PlacementDelay.Expired()) {

		switch (Exit_Object(Factory->Get_Object())) {

			/*
			**	If the object could not leave the factory, then either request
			**	a transport, place the (what must be a) building using another method, or
			**	abort the production and refund money.
			*/
			case OBJEXIT_FAILED:
				Factory->Abandon();
				delete Factory;
				Factory = 0;
				factoryfail = true;
				break;

			case OBJEXIT_SUCCESS:
				Factory->Completed();
				delete Factory;
				Factory = 0;
				break;

			case OBJEXIT_BLOCKED:
				PlacementDelay = TICKS_PER_SECOND*3;
				break;

		}
	}

	/*
	**	For computer controlled buildings, determine what should be produced and start
	**	production accordingly.
	*/
	if (!House->IsHuman && Mission != MISSION_CONSTRUCTION && Mission != MISSION_DECONSTRUCTION) {

		/*
		**	Possibly start repair process if the building is below half strength.
		*/
		// Nyerguds's C&C Patch Project v1.04: Fix sellback chance relying on map number.
		// Fix sellback chance becoming 100% for higher mission numbers in the New Missions list.
		// Make it depend on set buildlevel rather than on mission number.
		int scenario = GameToPlay != GAME_NORMAL ? 20 : MIN(BuildLevel, 20);
		int ratio = 0x0040;
		if (scenario > 6) ratio = 0x0080;
		if (scenario > 10) ratio = 0x00C0;
		if (Class->IsRepairable && Health_Ratio() <= ratio) {
			if (House->Available_Money() >= REPAIR_THRESHOLD) {
				Repair(1);
			// Nyerguds's C&C Patch Project v1.04: Never sell the Temple in the final GDI campaign mission.
			} else if (IsTickedOff && scenario > 2 && !Trigger &&
				(GameToPlay != GAME_NORMAL || Scenario != 15 || ScenPlayer != SCEN_PLAYER_GDI || *this != STRUCT_TEMPLE)
				&& Random_Pick(0, 50) < scenario) {
				Sell_Back(1);
			}
		}

		/*
		**	Buildings that produce other objects have special factory logic handled here.
		*/
		if (Class->ToBuild != RTTI_NONE) {

			if (Factory) {

				/*
				**	If production has halted, then just abort production and make the
				**	funds available for something else.
				*/
				if (PlacementDelay.Expired() && !Factory->Is_Building()) {
					Factory->Abandon();
					delete Factory;
					Factory = 0;
				}

			} else {

				/*
				**	Only look to start production if there is at least a small amount of
				**	money available. In cases where there is no practical money left, then
				**	production can never complete -- don't bother starting it.
				*/
				if (House->IsStarted && House->Available_Money() > 10) {
					// Nyerguds's C&C Patch Project v1.04: If factory aborted, ask for a safer thing to build.
					TechnoTypeClass const * techno = House->Suggest_New_Object(Class->ToBuild, factoryfail);

					/*
					**	If a suitable object type was selected for production, then start
					**	producing it now.
					*/
					if (techno) {
						Factory = new FactoryClass;
						if (Factory) {
							if (!Factory->Set(*techno, *House)) {
								delete Factory;
								Factory = 0;
							} else {
								Factory->Start();
							}
						}
					}
				}
			}
		}
	}

	/*
	**	Check for demolition timeout. When timeout has expired, the building explodes.
	*/
	if (IsGoingToBlow && CountDown.Expired()) {
		SabotagedType = Class->Type;
		int damage = 5000;
		Take_Damage(damage, 0, WARHEAD_FIRE, As_Techno(WhomToRepay));
		Mark(MARK_CHANGE);
	}

	// Nyerguds's C&C Patch Project v1.04: Migrated all recoil handling to TechnoClass.
	// Recoil state handling is now 100% migrated to TechnoClass, where it belongs.
#ifdef NYERPATCH_OBSOLETE
	/*
	**	If the building was in a recoil state (as it would be just as it fires), then
	**	restore the building.
	*/
	if (IsInRecoilState) {
		IsInRecoilState = false;
		Mark(MARK_CHANGE);
	}
#endif

	/*
	**	Turret equiped buildings must handle turret rotation logic here. This entails
	**	rotating the turret to the desired facing as well as figuring out what that
	**	desired facing should be.
	*/
	if (Class->IsTurretEquipped && Mission != MISSION_CONSTRUCTION && Mission != MISSION_DECONSTRUCTION) {

		/*
		**	Rotate turret to match desired facing.
		*/
		if (PrimaryFacing.Is_Rotating()) {
			if (*this == STRUCT_SAM) {
				if (PrimaryFacing.Rotation_Adjust(15)) {
					Mark(MARK_CHANGE);
				}
			} else {
				if (PrimaryFacing.Rotation_Adjust(12)) {
					Mark(MARK_CHANGE);
				}
			}
		}
	}
}


/***********************************************************************************************
 * BuildingClass::Unlimbo -- Removes a building from limbo state.                              *
 *                                                                                             *
 *    Use this routine to transform a building that has been held in limbo                     *
 *    state, into one that really exists on the map. Once a building as                        *
 *    been unlimboed, then it becomes a normal object in the game world.                       *
 *                                                                                             *
 * INPUT:   pos   -- The position to place the building on the map.                            *
 *                                                                                             *
 *          dir (optional) -- not used for this class                                          *
 *                                                                                             *
 * OUTPUT:  bool; Was the unlimbo successful?                                                  *
 *                                                                                             *
 * WARNINGS:   The unlimbo operation might not be successful if the                            *
 *             building could not be placed at the location specified.                         *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   04/16/1994 JLB : Created.                                                                 *
 *   06/07/1994 JLB : Matches virtual function format for base class.                          *
 *   05/09/1995 JLB : Handles wall placement.                                                  *
 *   06/18/1995 JLB : Checks for wall legality before placing down.                            *
 *=============================================================================================*/
bool BuildingClass::Unlimbo(COORDINATE coord, DirType dir)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool BuildingClass::Unlimbo(COORDINATE coord, DirType dir)");
#endif
	Validate();
#ifdef OBSOLETE
	if (*this == STRUCT_ROAD) {
		if (Can_Enter_Cell(Coord_Cell(coord), FACING_NONE) == MOVE_OK) {
			ObjectClass * o = OverlayTypeClass::As_Reference(OVERLAY_ROAD).Create_One_Of(House);
			if (o && o->Unlimbo(coord)) {
				Transmit_Message(RADIO_OVER_OUT);
				delete this;
				return(true);
			}
		}
		return(false);
	}
#endif

	/*
	**	If this is a wall type building, then it never gets unlimboed. Instead, it gets
	**	converted to an overlay type.
	*/
	if (Class->IsWall) {
		// Nyerguds's C&C Patch Project v1.04: Look up wall overlay type by ini name.
		// The Overlay<->building link for walls is now always looked up on ini name.
		OverlayType ovl = OverlayTypeClass::From_Name(Class->IniName);
		if (ovl != OVERLAY_NONE) {
			OverlayTypeClass otc = OverlayTypeClass::As_Reference(ovl);
			if (otc.IsWall && Can_Enter_Cell(Coord_Cell(coord), FACING_NONE) == MOVE_OK) {
				CellClass * c = &Map[Coord_Cell(coord)];
				if (c->Overlay == ovl && c->Owner == *House && (c->OverlayData >> 4) > 0) {
					// Nyerguds's C&C Patch Project v1.04: Allow wall repair-replacement.
					c->OverlayData = 0;
					c->Wall_Update(ovl);
					// This acts as if the wall was sold and then replaced, so you get a refund.
					House->Refund_Money(Refund_Amount());
					Transmit_Message(RADIO_OVER_OUT);
					delete this;
					return(true);
				} else {
					ObjectClass * o = otc.Create_One_Of(House);
					if (o && o->Unlimbo(coord)) {
						c->Owner = House->Class->House;
						Transmit_Message(RADIO_OVER_OUT);
						delete this;
						return(true);
					}
				}
			}
		}
		return(false);
	}

	/*
	**	Normal building unlimbo process.
	*/
	if (TechnoClass::Unlimbo(coord, dir)) {

		/*
		**	Ensure that the owning house knows about the
		**	new object.
		*/
		House->BScan |= (1L << Class->Type);
		House->ActiveBScan |= (1L << Class->Type);

		/*
		**	Update the total factory type, assuming this building has a factory.
		*/
		switch (Class->ToBuild) {
			case RTTI_AIRCRAFTTYPE:
				House->AircraftFactories++;
				break;

			case RTTI_INFANTRYTYPE:
				House->InfantryFactories++;
				break;

			case RTTI_UNITTYPE:
				House->UnitFactories++;
				break;

			case RTTI_BUILDINGTYPE:
				House->BuildingFactories++;
				break;

			default:
				break;
		}

		/*
		**	Possibly the sidebar will be affected by this addition.
		*/
		House->IsRecalcNeeded = true;
		LastStrength = 0;

		if ((!IsDiscoveredByPlayer && Map[Coord_Cell(coord)].IsVisible) || GameToPlay != GAME_NORMAL) {
			Revealed(PlayerPtr);
		}
		if (!House->IsHuman) {
			Revealed(House);
		}

		if (IsOwnedByPlayer) {
			Map.PowerClass::IsToRedraw = true;
			Map.Flag_To_Redraw(false);
		}
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * BuildingClass::Take_Damage -- Inflicts damage points upon a building.                       *
 *                                                                                             *
 *    This routine will inflict damage points upon the specified building.                     *
 *    It will handle the damage animation and building destruction. Use                        *
 *    this routine whenever a building is attacked.                                            *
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
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/21/1991     : Created.                                                                 *
 *   04/15/1994 JLB : Converted to member function.                                            *
 *   04/16/1994 JLB : Added warhead modifier to damage.                                        *
 *   06/03/1994 JLB : Added source of damage as target value.                                  *
 *   06/20/1994 JLB : Source is a base class pointer.                                          *
 *   11/22/1994 JLB : Shares base damage handler for techno objects.                           *
 *   07/15/1995 JLB : Power ratio gets adjusted.                                               *
 *   11/26/2025 MM  : Added argument for indicating animation burn damage.                     *
 *   11/26/2025 MM  : Added argument for house in case no full source is available.            *
 *=============================================================================================*/
ResultType BuildingClass::Take_Damage(int & damage, int distance, WarheadType warhead, TechnoClass * source, HousesType house, bool fromburn)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ResultType BuildingClass::Take_Damage(int & damage, int distance, WarheadType warhead, TechnoClass * source, HousesType house, bool fromburn)");
#endif
	Validate();
	ResultType res = RESULT_NONE;
	int shakes;

	if (this != source) {
		if (source) Base_Is_Attacked(source);

		short const *offset = Occupy_List();

		/*
		**	SPECIAL CASE:
		**	SAM sites that are closed will take half damage, but never less than one point.
		*/
		if (*this == STRUCT_SAM && Status == SAM_UNDERGROUND) {
			damage /= 2;
			damage++;
		}

		/*
		**	Damage from an ion cannon against the Temple of Nod in the campaign does
		**	more damage than usual.
		*/
		if (GameToPlay == GAME_NORMAL && *this == STRUCT_TEMPLE && warhead == WARHEAD_PB) {
			damage += damage/2;
		}

		/*
		**	Perform the low level damage assessment.
		*/
		res = TechnoClass::Take_Damage(damage, distance, warhead, source, house, fromburn);

		switch (res) {
			case RESULT_DESTROYED:
				Death_Announcement(source);

				/*
				**	Destroy all attached objects.
				*/
				while (Attached_Object()) {
					FootClass * obj = Detach_Object();
					Detach_All(true);
					if (obj) {
						// Nyerguds's C&C Patch Project v1.04: Fix "Unable to build more" logic.
						// If heap is in overflow state, this removal will fix that.
						RTTIType otype = obj->What_Am_I();
						bool has_overflow = TechnoTypeClass::Is_Heap_Full(otype);
						delete obj;
						if (has_overflow) {
							Map.Column[Map.Which_Column(otype)].Flag_To_Redraw();
						}
					}
				}

				Sound_Effect(VOC_XPLOBIG4, Coord);
				while (*offset != REFRESH_EOL) {
					CELL cell = Coord_Cell(Coord) + *offset++;

					/*
					**	If the building is destroyed, then lots of
					**	explosions occur.
					*/
					new SmudgeClass(Random_Pick(SMUDGE_CRATER1, SMUDGE_CRATER6), Cell_Coord(cell));
					if (Random_Pick(0, 1) == 0) {
						new AnimClass(ANIM_FIRE_SMALL, Coord_Scatter(Cell_Coord(cell), 0x0080), Random_Pick(0, 7), Random_Pick(1, 3));
						if (Random_Pick(0, 1) == 0) {
							new AnimClass(ANIM_FIRE_MED, Coord_Scatter(Cell_Coord(cell), 0x0040), Random_Pick(0, 7), Random_Pick(1, 3));
						}
					}
					//Start_Profiler();
					new AnimClass(ANIM_FBALL1, Coord_Scatter(Cell_Coord(cell), 0x0040), Random_Pick(0,3));
				}

				shakes = Class->Cost_Of() / 400;
				if (shakes) {
					Shake_Screen(shakes);
				}
				Sound_Effect(VOC_CRUMBLE, Coord);

				/*
				**	A building's destruction will not immediately cause its
				**	removal; it will remain on the map in its collapsed state for
				**	a brief moment, while the explosions play out. The AI function
				**	will handle the rest when the countdown finishes.
				*/
				if (Mission == MISSION_DECONSTRUCTION) {
					CountDown = 0;
					Set_Rate(0);
				} else {
					CountDown = 8;
				}

				/*
				**	A destruction of the Temple by an ion cannon requires a global
				**	remembering of this fact. The finale uses this information to
				**	play the correct movie.
				*/
				// Nyerguds's C&C Patch Project v1.04: Fixed temple ion cannon status resetting.
				if (*this == STRUCT_TEMPLE && warhead == WARHEAD_PB) {
					TempleIoned = true;
				}
				break;

			case RESULT_HALF:
				if (*this == STRUCT_PUMP) {
					Flame_Out();
					Flame_Spout();
				}
				// Fall into next case.

			case RESULT_MAJOR:
				Sound_Effect(VOC_XPLOBIG4, Coord);
				// Nyerguds's C&C Patch Project v1.04: Fire damage re-ignite fix.
				// Do not re-ignite the building if the damage came from burning down.
				if (fromburn) {
					break;
				}
				while (*offset != REFRESH_EOL) {
					CELL cell = Coord_Cell(Coord) + *offset++;
					AnimClass * anim = NULL;

					/*
					**	Show pieces of fire to indicate that a significant change in
					**	damage level has occurred.
					*/
				// Nyerguds's C&C Patch Project v1.04: No fire on buildings deemed "not flammable".
				// Nyerguds's C&C Patch Project v1.04: Burns now remember who caused them.
					if (Class->IsFlammable && warhead == WARHEAD_FIRE) {
						switch (Random_Pick(0, 13)) {
							case 0:
							case 1:
							case 2:
							case 3:
							case 4:
								anim = new AnimClass(ANIM_ON_FIRE_SMALL, Coord_Scatter(Cell_Coord(cell), 0x0060), 0, Random_Pick(1, 3), source, house);
								break;

							case 5:
							case 6:
							case 7:
								anim = new AnimClass(ANIM_ON_FIRE_MED, Coord_Scatter(Cell_Coord(cell), 0x0060), 0, Random_Pick(1, 3), source, house);
								break;

							case 8:
								anim = new AnimClass(ANIM_ON_FIRE_BIG, Coord_Scatter(Cell_Coord(cell), 0x0060), source, house);
								break;

							case 9:
							case 10:
							case 11:
							case 12:
							case 13:
								break;
						}
					} else {
						if (Random_Pick(0, 1) == 0) {
							anim = new AnimClass(ANIM_FIRE_SMALL, Coord_Scatter(Cell_Coord(cell), 0x0060), Random_Pick(0, 7), Random_Pick(1, 3), source, house);
						}
					}

					/*
					**	If the animation was created, then attach it to the building.
					*/
					if (anim) {
						anim->Attach_To(this);
					}
				}
				break;

			case RESULT_NONE:
				break;
		}

		if (source && res != RESULT_NONE) {

			/*
			**	If any damage occurred, then inform the house of this fact. If it is the player's
			**	house, it might announce this fact.
			*/
			House->Attacked();

			// Nyerguds's C&C Patch Project v1.04: WhoLastHurtMe is now saved in the burn animation.
#ifdef NYERPATCH_OBSOLETE
			/*
			** Save the type of the house that's doing the damage, so if the building burns
			** to death credit can still be given for the kill
			*/
			WhoLastHurtMe = source->Owner();
#endif

			/*
			**	When certain buildings are hit, they "snap out of it" and
			**	return fire if they are able and allowed.
			*/
			if (*this != STRUCT_SAM &&
				!House->Is_Ally(source) &&
				Class->Primary != WEAPON_NONE &&
				(!Target_Legal(TarCom) || !In_Range(TarCom))) {

				if (source->What_Am_I() != RTTI_AIRCRAFT && (!House->IsHuman || Special.IsSmartDefense)) {
					Assign_Target(source->As_Target());
				} else {

					/*
					**	Generate a random rotation effect since there is nothing else that this
					**	building can do.
					*/
					if (!PrimaryFacing.Is_Rotating()) {
						PrimaryFacing.Set_Desired(Random_Pick(DIR_N, DIR_MAX));
					}
				}
			}
		}
	}

	return(res);
}


/***********************************************************************************************
 * BuildingClass::Look -- Reveal map around building.                                          *
 *                                                                                             *
 *    Given a building, reveal the cells around the building in accordance                     *
 *    with the building's sighting range.                                                      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This is a very slow routine. Call only when necessary.                          *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/05/1992 JLB : Created.                                                                 *
 *   04/15/1994 JLB : Converted to member function.                                            *
 *=============================================================================================*/
void BuildingClass::Look(bool /*incremental*/)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Look(bool incremental)");
#endif
	Validate();
	if (IsOwnedByPlayer || IsDiscoveredByPlayer) {
		Map.Sight_From(Coord_Cell(Center_Coord()), Class->SightRange, false);
	}
}


/***********************************************************************************************
 * BuildingClass::new -- Allocates a building object from building pool.                       *
 *                                                                                             *
 *    This routine will allocate a building slot from the building alloc                       *
 *    system.                                                                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the allocated building. If NULL is                       *
 *          returned, then this indicates a failure to allocate.                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   04/11/1994 JLB : Created.                                                                 *
 *   04/21/1994 JLB : Converted to operator new.                                               *
 *   05/17/1994 JLB : Revamped allocation scheme                                               *
 *   07/29/1994 JLB : Simplified.                                                              *
 *=============================================================================================*/
void * BuildingClass::operator new(size_t )
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void * BuildingClass::operator new(size_t )");
#endif
	void * ptr = Buildings.Allocate();
	if (ptr) {
		((BuildingClass *)ptr)->IsActive = true;
	}
	return(ptr);
}


/***********************************************************************************************
 * BuildingClass::delete -- Deallocates building object.                                       *
 *                                                                                             *
 *    This is the memory deallocation operation for a building object.                         *
 *    Since buildings are allocated out of a fixed memory block, all that                      *
 *    is needed is to flag the unit as inactive.                                               *
 *                                                                                             *
 * INPUT:   ptr   -- Pointer to building to deallocate.                                        *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   04/21/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::operator delete(void *ptr)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::operator delete(void *ptr)");
#endif
	if (ptr) {
		((BuildingClass *)ptr)->IsActive = false;
	}
	Buildings.Free((BuildingClass *)ptr);
}


/***********************************************************************************************
 * BuildingClass::BuildingClass -- Constructor for buildings.                                  *
 *                                                                                             *
 *    This routine inserts a building into the object tracking system.                         *
 *    It is placed into a limbo state unless a location is provided for                        *
 *    it to unlimbo at.                                                                        *
 *                                                                                             *
 * INPUT:   type  -- The structure type to make this object.                                   *
 *                                                                                             *
 *          house -- The owner of this building.                                               *
 *                                                                                             *
 *          pos   -- The position to unlimbo the building. If -1 is                            *
 *                   specified, then the building remains in a limbo                           *
 *                   state.                                                                    *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   04/21/1994 JLB : Created.                                                                 *
 *   08/07/1995 JLB : Fixed act like value to match expected value.                            *
 *=============================================================================================*/
BuildingClass::BuildingClass(StructType type, HousesType house) :
	Class(&BuildingTypeClass::As_Reference(type)),
	TechnoClass(house)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("BuildingClass::BuildingClass(StructType type, HousesType house)");
#endif
	PlacementDelay = 0;
	LastStrength = 0;
	ActLike = House->ActLike;
	BState = BSTATE_NONE;
	CountDown.Set(0);
	Factory = 0;
	House->CurBuildings++;
	WhomToRepay = TARGET_NONE;
	IsCaptured = false;
	IsCharged = false;
	IsCharging = false;
	IsSurvivorless = false;
	IsGoingToBlow = false;
	IsReadyToCommence = false;
	IsRepairing = false;
	IsSecondShot = !Class->IsTwoShooter;
	IsWrenchVisible = false;
	QueueBState = BSTATE_NONE;
	Strength = Class->MaxStrength;
#ifdef NYERPATCH_OBSOLETE
	WhoLastHurtMe = house;
#endif
	LastRepaired = TARGET_NONE;
	Ammo = Class->MaxAmmo;

	/*
	**	Make sure that newly built house specific building types will act like
	**	the house they are supposed to act like, regardless of who the current
	**	owner may happen to be.
	*/
	if ((type == STRUCT_AIRSTRIP || type == STRUCT_HAND) && house != HOUSE_BAD) {
		ActLike = HOUSE_BAD;
		IsCaptured = true;
	}
	if ((type == STRUCT_WEAP || type == STRUCT_BARRACKS) && house != HOUSE_GOOD) {
		ActLike = HOUSE_GOOD;
		IsCaptured = true;
	}

	if (GameToPlay == GAME_INTERNET){
		House->BuildingTotals->Increment_Unit_Total( (int) type);
	}

}


/***********************************************************************************************
 * BuildingClass::~BuildingClass -- Destructor for building type objects.                      *
 *                                                                                             *
 *    This destructor for building objects will put the building in limbo if possible.         *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/18/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
BuildingClass::~BuildingClass(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("BuildingClass::~BuildingClass(void)");
#endif
	if (GameActive && Class) {
		if (House) {
			House->CurBuildings--;
		}
		Limbo();
	}
}


/***********************************************************************************************
 * BuildingClass::Drop_Debris -- Drops rubble when building is destroyed.                      *
 *                                                                                             *
 *    This routine is called when a building is destroyed. It handles                          *
 *    placing the rubble down.                                                                 *
 *                                                                                             *
 * INPUT:   source  -- The techno that sabotaged this building to cause it to die.             *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/14/1994 JLB : Created.                                                                 *
 *   06/13/1995 JLB : Added smoke and normal infantry survivor possibility.                    *
 *   07/16/1995 JLB : Survival rate depends on if captured or sabotaged.                       *
 *=============================================================================================*/
void BuildingClass::Drop_Debris(TARGET source)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Drop_Debris(TARGET source)");
#endif
	Validate();
	CELL	const *offset;
	CELL	cell;

	/*
	**	Special case for Chan to run from destroyed technology building.
	*/
	HousesType house = HOUSE_NONE;
	TechnoClass * attacker = NULL;
	if (Target_Legal(source)) {
		attacker = As_Techno(source);
		if (attacker) {
			house = *attacker->House;
		}
	}
	Spawn_Mission_Target(attacker, house);

	/*
	**	Infantry could run out of a destroyed building.
	*/
	if (!House->IsToDie && !IsSurvivorless) {
		/*
		**	Generate random survivors from the destroyed building.
		*/
		cell = Coord_Cell(Coord);
		offset = Occupy_List();
		int odds = 2;
		//source != TARGET_NONE
		bool isSabotaged = Target_Legal(source);
		if (isSabotaged) odds -= 1;
		if (IsCaptured) odds += 6;
		while (*offset != REFRESH_EOL) {
			CELL	newcell;
			newcell = cell + *offset++;
			InfantryClass * i = NULL;

			if (Random_Pick(0, odds) == 1) {
				i = new InfantryClass(Crew_Type(), House->Class->House);
				if (i) {
					// Nyerguds's C&C Patch Project v1.04: Fix "Unable to build more" logic.
					// Spawning crew caused infantry overflow. Refresh sidebar.
					if (TechnoTypeClass::Is_Heap_Full(RTTI_INFANTRY)) {
						Map.Column[Map.Which_Column(RTTI_INFANTRY)].Flag_To_Redraw();
					}
					if (Class->Get_Buildup_Data() != NULL && i->Class->IsCivilian) i->IsTechnician = true;
					ScenarioInit++;
					if (i->Unlimbo(Cell_Coord(newcell), DIR_N)) {
						i->Strength = Random_Pick(5, (int)i->Class->MaxStrength);
						ScenarioInit--;
						i->Scatter(0, true);
						ScenarioInit++;
						// Nyerguds's C&C Patch Project v1.04: Fix for C4 survivors instantly firing.
						// If not armed (e.g. Engineer), don't use 'isSabotaged' logic.
						if (isSabotaged && !House->Is_Ally(As_Object(source)) && i->Is_Weapon_Equipped()) {
							// If the death is the result of C4 exploding, make survivors dazed.
							// 5 is just enough to prevent that initial shot before the Scatter order takes hold.
							i->Arm = 5;
							// Guard Area works a lot better than an Attack order; this makes them keep chasing.
							i->Assign_Mission(MISSION_GUARD_AREA);
							i->Assign_Target(source);
						} else {
							if (House->IsHuman) {
								i->Assign_Mission(MISSION_GUARD);
							} else {
								i->Assign_Mission(MISSION_HUNT);
							}
						}
					} else {
						delete i;
					}
					ScenarioInit--;
				}
			}

			/*
			**	Possibly add some smoke rising from the ashes of the building.
			*/
			switch (Random_Pick(0, 5)) {
				case 0:
				case 1:
				case 2:
					new AnimClass(ANIM_SMOKE_M, Coord_Scatter(Cell_Coord(newcell), 0x0050, false), Random_Pick(0, 5), Random_Pick(1, 2));
					break;

				default:
					break;
			}

			/*
			**	The building always scars the ground in some fashion.
			*/
			if (Random_Pick(0, 3) == 0) {
				new SmudgeClass(Random_Pick(SMUDGE_SCORCH1, SMUDGE_SCORCH6), Cell_Coord(newcell));
			} else {
				// Nyerguds's TUC Quick Fix Patch v1.02: craters
				new SmudgeClass(Random_Pick(SMUDGE_CRATER1, SMUDGE_CRATER6), Cell_Coord(newcell)); // Coord_Scatter(Cell_Coord(newcell), 0x0080, false));
			}
		}
	}
}


/***********************************************************************************************
 * BuildingClass::Active_Click_With -- Handles clicking on the map while the building is selected.*
 *                                                                                             *
 *    This interface routine handles when the player clicks on the map while this building     *
 *    is currently selected. This is used to assign an override target to a turret or          *
 *    guard tower.                                                                             *
 *                                                                                             *
 * INPUT:   target   -- The target that was clicked upon.                                      *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/28/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Active_Click_With(ActionType action, ObjectClass * object)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Active_Click_With(ActionType action, ObjectClass * object)");
#endif
	Validate();
	if ((action == ACTION_ATTACK || action == ACTION_ATTACK_NOW)) {
		Player_Assign_Mission(MISSION_ATTACK, object->As_Target());
	}

	if (action == ACTION_SELF && Class->IsFactory) {
		OutList.Add(EventClass(EventClass::PRIMARY, As_Target()));
	}
}


/***********************************************************************************************
 * BuildingClass::Active_Click_With -- Handles cell selection for buildings.                   *
 *                                                                                             *
 *    This routine really only serves one purpose -- to allow targeting of the ground for      *
 *    buildings that are euipped with weapons.                                                 *
 *                                                                                             *
 * INPUT:   action   -- The requested action to perform.                                       *
 *                                                                                             *
 *          cell     -- The cell location to perform the action upon.                          *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/04/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Active_Click_With(ActionType action, CELL cell)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Active_Click_With(ActionType action, CELL cell)");
#endif
	Validate();
	if ((action == ACTION_ATTACK || action == ACTION_ATTACK_NOW)) {
		Player_Assign_Mission(MISSION_ATTACK, ::As_Target(cell));
	}
}


/***********************************************************************************************
 * BuildingClass::Assign_Target -- Assigns a target to the building.                           *
 *                                                                                             *
 *    Assigning of a target to a building makes sense if the building is one that can attack.  *
 *    This routine would be used to assign the attack target to a turret or guard tower.       *
 *                                                                                             *
 * INPUT:   target   -- The target that was clicked on while this building was selected.       *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/28/1994 JLB : Created.                                                                 *
 *   11/02/1994 JLB : Checks for range before assigning target.                                *
 *=============================================================================================*/
void BuildingClass::Assign_Target(TARGET target)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Assign_Target(TARGET target)");
#endif
	Validate();
	if (*this != STRUCT_SAM && !In_Range(target, 0)) {
		target = TARGET_NONE;
	}

	TechnoClass::Assign_Target(target);
}


/***********************************************************************************************
 * BuildingClass::Init -- Initialize the building system to an empty null state.               *
 *                                                                                             *
 *    This routine initializes the building system in preparation for a scenario load.         *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/19/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Init(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Init(void)");
#endif
	BuildingClass *ptr;

	Buildings.Free_All();

	ptr = new BuildingClass();
	VTable = ((void **)(((char *)ptr) + sizeof(AbstractClass) - 4))[0];
	delete ptr;
}


/***********************************************************************************************
 * BuildingClass::Exit_Object -- Initiates an object to leave the building.                    *
 *                                                                                             *
 *    This function is used to cause an object to exit the building. It is called when a       *
 *    factory produces a vehicle or other mobile object and that object needs to exit the      *
 *    building to join the ranks of a regular unit. Typically, the object is placed down on    *
 *    the map such that it overlaps the building and then it is given a movement order so that *
 *    it will move to an adjacent free cell.                                                   *
 *                                                                                             *
 * INPUT:   base  -- Pointer to the object that is to exit the building.                       *
 *                                                                                             *
 * OUTPUT:  Returns the success rating for the exit attempt;                                   *
 *             0  = complete failure (refund money please)                                     *
 *             1  = temporarily prevented (try again later please)                             *
 *             2  = successful                                                                 *
 *                                                                                             *
 * WARNINGS:   The building is placed in radio contact with the object. The object is in a     *
 *             teathered condition. This condition will be automatically broken when the       *
 *             object reaches the adjacent square.                                             *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/28/1994 JLB : Created.                                                                 *
 *   04/10/1995 JLB : Handles building production by computer.                                 *
 *   06/17/1995 JLB : Handles refinery exit.                                                   *
 *=============================================================================================*/
ObjExitResultType BuildingClass::Exit_Object(TechnoClass * base)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ObjExitResultType BuildingClass::Exit_Object(TechnoClass * base)");
#endif
	Validate();
	if (!base) return(OBJEXIT_FAILED);

	TechnoTypeClass const * ttype = (TechnoTypeClass const *)&base->Class_Of();

	/*
	**	A unit exiting a building is always considered to be "locked". That means, it
	**	will be considered as to have legally entered the visible map domain.
	*/
	base->IsLocked = true;

	/*
	**	Find a good cell to unload the object to. The object, probably a vehicle
	**	will drive/walk to the adjacent free cell.
	*/
	CELL cell;
	COORDINATE start;
	DirType	dir;
	switch (base->What_Am_I()) {

		case RTTI_AIRCRAFT:
			if (!In_Radio_Contact()) {
				AircraftClass *air = (AircraftClass *)base;

				air->Altitude = 0;
				ScenarioInit++;
				if (air->Unlimbo(Docking_Coord(), air->Pose_Dir())) {
					// Nyerguds's C&C Patch Project v1.04: Look around when exiting.
					air->Look(false);
					Transmit_Message(RADIO_HELLO, air);
					Transmit_Message(RADIO_TETHER);
					ScenarioInit--;
					return(OBJEXIT_SUCCESS);
				}
				ScenarioInit--;
			} else {
				AircraftClass *air = (AircraftClass *)base;

				if (Cell_X(Coord_Cell(Center_Coord())) - Map.MapCellX < Map.MapCellWidth/2) {
					cell = XY_Cell(Map.MapCellX-1, Random_Pick(0, Map.MapCellHeight-1)+Map.MapCellY);
				} else {
					cell = XY_Cell(Map.MapCellX+Map.MapCellWidth, Random_Pick(0, Map.MapCellHeight-1)+Map.MapCellY);
				}
				ScenarioInit++;
				if (air->Unlimbo(Cell_Coord(cell), DIR_N)) {
					// Nyerguds's C&C Patch Project v1.04: Look around when exiting.
					air->Look(false);
					air->Assign_Destination(::As_Target(Nearby_Location(air)));
					air->Assign_Mission(MISSION_MOVE);
					ScenarioInit--;
					return(OBJEXIT_SUCCESS);
				}
				ScenarioInit--;
			}
			break;

		case RTTI_INFANTRY:
		case RTTI_UNIT:
			switch (Class->Type) {
				case STRUCT_REFINERY:
					if (base->What_Am_I() == RTTI_UNIT) {
						cell = Coord_Cell(Center_Coord());
						UnitClass * unit = (UnitClass *)base;

						cell = Adjacent_Cell(cell, FACING_SW);
						ScenarioInit++;
						if (unit->Unlimbo(Coord_Add(unit->Coord, 0x00550060L), DIR_SW_X2)) {
							unit->PrimaryFacing = DIR_SW_X2;
							// Nyerguds's C&C Patch Project v1.04: Look around when exiting.
							unit->Look(false);
							Transmit_Message(RADIO_HELLO, unit);
							Transmit_Message(RADIO_TETHER);
							unit->Assign_Mission(MISSION_HARVEST);
							unit->Force_Track(DriveClass::OUT_OF_REFINERY, Cell_Coord(cell));
							unit->Set_Speed(128);
						}
						ScenarioInit--;
					} else {
						base->Scatter(true);
					}
					break;

				case STRUCT_AIRSTRIP:
					if (Create_Special_Reinforcement(House, AircraftTypeClass::As_Pointer(AIRCRAFT_CARGO), ttype, TMISSION_UNLOAD, As_Target())) {
						delete base;
						return(OBJEXIT_SUCCESS);
					}
					return(OBJEXIT_FAILED);

				case STRUCT_WEAP:
					ScenarioInit++;
					if (base->Unlimbo(Coord_Add(Coord, Class->ExitPoint), DIR_SW)) {
//						base->Assign_Mission(MISSION_MOVE);
//						base->Assign_Destination(::As_Target(As_Cell(Coord)+MAP_CELL_W*2));
						base->Mark(MARK_UP);
						base->Coord = Coord_Add(Coord, Class->ExitPoint);
						base->Mark(MARK_DOWN);
						// Nyerguds's C&C Patch Project v1.04: Look around when exiting.
						base->Look(false);
						Transmit_Message(RADIO_HELLO, base);
						Transmit_Message(RADIO_TETHER);
						Assign_Mission(MISSION_UNLOAD);
						ScenarioInit--;
						return(OBJEXIT_SUCCESS);
					}
					ScenarioInit--;
					break;

				case STRUCT_BARRACKS:
				case STRUCT_HAND:
					cell = Find_Exit_Cell(base);

#ifdef OBSOLETE
					CELL	const *ptr;
					bool	found = false;

					ptr = Class->ExitList;
					while (*ptr != REFRESH_EOL) {
						cell = Coord_Cell(Coord) + *ptr++;
						if (base->Can_Enter_Cell(cell) == MOVE_OK) {
							found = true;
							break;
						}
					}
#endif

					if (cell) {
						dir = Direction(cell);
						start = Coord_Add(Coord, Class->ExitPoint);

						ScenarioInit++;
						if (base->Unlimbo(start, dir)) {
							// Nyerguds's C&C Patch Project v1.04: Look around when exiting.
							base->Look(false);
							base->Assign_Mission(MISSION_MOVE);
							base->Assign_Destination(::As_Target(cell));

							/*
							**	Establish radio contact so unload coordination can occur. This
							**	radio contact should always succeed.
							*/
							if (Transmit_Message(RADIO_HELLO, base) == RADIO_ROGER) {
								Transmit_Message(RADIO_UNLOAD);
							}
							ScenarioInit--;
							return(OBJEXIT_SUCCESS);
						}
						ScenarioInit--;
					}
					break;
				default:
					// Nyerguds's C&C Patch Project v1.04: Default case for exiting from a building.
					cell = Find_Exit_Cell(base);
					if (cell) {
						dir = Direction(cell);
					} else {
						dir = DIR_S;
					}
					if (Class->ExitPoint != 0) {
						start = Coord_Add(Coord, Class->ExitPoint);
					} else {
						// Start on center, go on until it has the most southern edge.
						CELL startcell = Coord_Cell(Coord_Add(Coord, Class->Center));
						int row = Cell_X(Coord_Cell(start));
						int col = Cell_Y(Coord_Cell(start));
						CELL home = Coord_Cell(Coord);
						short const *occupy = Occupy_List();

						while (*occupy != REFRESH_EOL) {
							CELL newcell = home + *occupy++;
							if (Cell_Y(newcell) == col && Cell_X(newcell) > row) {
								startcell = cell;
							}
						}
						start = Cell_Coord(startcell);
					}
					ScenarioInit++;
					if (base->Unlimbo(start, dir)) {
							// Nyerguds's C&C Patch Project v1.04: Look around when exiting.
							base->Look(false);
							if (cell) {
								base->Assign_Mission(MISSION_MOVE);
								base->Assign_Destination(::As_Target(cell));
							} else {
								ScenarioInit--;
								base->Scatter(0, true);
								ScenarioInit++;
							}

							/*
							**	Establish radio contact so unload coordination can occur. This
							**	radio contact should always succeed.
							*/
							if (Transmit_Message(RADIO_HELLO, base) == RADIO_ROGER) {
								Transmit_Message(RADIO_UNLOAD);
							}
							ScenarioInit--;
							return(OBJEXIT_SUCCESS);
					}
					ScenarioInit--;
			}
			break;

		case RTTI_BUILDING:

			if (!House->IsHuman) {
				/*
				**	Find the next available spot to place this newly created building. If the
				**	building could be placed at the desired location, fine. If not, then this
				**	routine will return failure. The calling routine will probably abandon this
				**	building in preference to building another.
				*/
				// Nyerguds's C&C Patch Project v1.04: On failure, scan more base nodes of the same type.
				StructType toBuild = ((BuildingClass *)base)->Class->Type;
				BaseNodeClass * node = Base.Next_Buildable(*House, toBuild);
				while (node) {
					// Center to scatter away from.
					CELL cell = Coord_Cell(node->Coord);
					int blocked =  Flush_For_Placement(toBuild, cell, *House, this);
					// Blocked by friendlies: try again after they scattered.
					if (blocked == 1) {
						return(OBJEXIT_BLOCKED);
					}
					if (blocked == 0) {
						// Should be unblocked; if this fails, something unknown (like a bib) is blocking it.
						// Nyerguds's C&C Patch Project v1.04: Make computer-owned Construction Yards animate when placing.
						Transmit_Message(RADIO_HELLO, base);
						if (base->Unlimbo(node->Coord)) {
							return(OBJEXIT_SUCCESS);
						}
						// Unlimbo failed; abort radio contact.
						Transmit_Message(RADIO_OVER_OUT);
					}
					// blocked == 2 or Unlimbo failed. Try next node after this one.
					node = Base.Next_Buildable(*House, toBuild, node);
				}
			}
			break;
	}

	/*
	**	Failure to exit the object results in a false return value.
	*/
	return(OBJEXIT_FAILED);
}


/***********************************************************************************************
 * BuildingClass::Update_Buildables -- Informs sidebar of additional construction options.     *
 *                                                                                             *
 *    This routine will tell the sidebar of objects that can be built. The function is called  *
 *    whenever a building matures.                                                             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/11/1994 JLB : Created.                                                                 *
 *   12/23/1994 JLB : Only updates for PLAYER buildings.                                       *
 *=============================================================================================*/
void BuildingClass::Update_Buildables(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Update_Buildables(void)");
#endif
	Validate();
	if (House == PlayerPtr && !IsInLimbo && IsDiscoveredByPlayer) {
		switch (Class->ToBuild) {
			StructType i;
			UnitType u;
			InfantryType f;
			AircraftType a;

			case RTTI_BUILDINGTYPE:
				for (i = STRUCT_FIRST; i < STRUCT_COUNT; i++) {
					if (PlayerPtr->Can_Build(i, ActLike)) {
//						if (BuildingTypeClass::As_Reference(i).Who_Can_Build_Me(true, true, ActLike)) {
							Map.Add(RTTI_BUILDINGTYPE, i);
//						}
					}
				}
				break;

			case RTTI_UNITTYPE:
				for (u = UNIT_FIRST; u < UNIT_COUNT; u++) {
					if (PlayerPtr->Can_Build(u, ActLike)) {
//						if (UnitTypeClass::As_Reference(u).Who_Can_Build_Me(true, true, ActLike)) {
							Map.Add(RTTI_UNITTYPE, u);
//						}
					}
				}
				break;

			case RTTI_INFANTRYTYPE:
				for (f = INFANTRY_FIRST; f < INFANTRY_COUNT; f++) {
					if (PlayerPtr->Can_Build(f, ActLike)) {
//						if (InfantryTypeClass::As_Reference(f).Who_Can_Build_Me(true, true, ActLike)) {
							Map.Add(RTTI_INFANTRYTYPE, f);
//						}
					}
				}
				break;

			case RTTI_AIRCRAFTTYPE:
				for (a = AIRCRAFT_FIRST; a < AIRCRAFT_COUNT; a++) {
					if (PlayerPtr->Can_Build(a, ActLike)) {
//						if (AircraftTypeClass::As_Reference(a).Who_Can_Build_Me(true, true, ActLike)) {
							Map.Add(RTTI_AIRCRAFTTYPE, a);
//						}
					}
				}
				break;
		}
	}
}


/***********************************************************************************************
 * BuildingClass::Fire_Out -- Handles when attached animation expires.                         *
 *                                                                                             *
 *    This routine is used to perform any fixups necessary when the attached animation has     *
 *    terminated. This occurs when the fire & smoke animation that a SAM site produces stops.  *
 *    At that point, normal reload procedures can commence.                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This is only called when all DAMAGE-DEALING animations expire.                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/30/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Fire_Out()
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Fire_Out()");
#endif
	Validate();
//	SAM = SAM_READY;
//	IsFiring = false;
}


/***********************************************************************************************
 * BuildingClass::Limbo -- Handles power adjustment as building goes into limbo.               *
 *                                                                                             *
 *    This routine will handle the power adjustments for the associated house when the         *
 *    building goes into limbo. This means that its power drain or production is subtracted    *
 *    from the house accumulated totals.                                                       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  bool; Was the building limboed?                                                    *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool BuildingClass::Limbo(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool BuildingClass::Limbo(void)");
#endif
	Validate();
//	HouseClass *housep;
//	RTTIType bld_type;

	if (!IsInLimbo) {

		/*
		**	Update the total factory type, assuming this building has a factory.
		*/
		switch (Class->ToBuild) {
			case RTTI_AIRCRAFTTYPE:
				House->AircraftFactories--;
				break;

			case RTTI_INFANTRYTYPE:
				House->InfantryFactories--;
				break;

			case RTTI_UNITTYPE:
				House->UnitFactories--;
				break;

			case RTTI_BUILDINGTYPE:
				House->BuildingFactories--;
				break;

			default:
				break;
		}

		House->IsRecalcNeeded = true;

		/*
		**	Update the power status of the owner's house.
		*/
		House->Adjust_Power(-Power_Output());
		House->Adjust_Drain(-Class->Drain);
		House->Adjust_Capacity(-Class->Capacity, true);
		if (House == PlayerPtr) {
			Map.PowerClass::IsToRedraw = true;
			Map.Flag_To_Redraw(false);
		}

#ifdef OBSOLETE
		/*
		**	If this building is building something, the FactoryClass doing the
		**	building must be deleted, as well as the object being built.
		**	- If this building is controlled by Computer AI, this building's Factory
		**	  pointer will point to the factory doing the building.
		**	- Otherwise, the owner House's Factory indices will indicate what's
		**	  being built.  (The player's sidebar also contains indices to indicate
		**	  what's being built, but those just echo the house's indices.)
		*/
		if (Factory) {
			Factory->Abandon();
			delete Factory;
			Factory = 0;
		}

		/*
		** If the owner HouseClass is building something, and this building can
		** build that thing, we may be the last building for that house that can
		** build that thing; if so, abandon production of it.
		*/
		housep = HouseClass::As_Pointer(Owner());
		if (housep) {
			FactoryClass * factory = 0;
			bld_type = RTTI_NONE;
			if (housep->AircraftFactory != -1 && Class->ToBuild == RTTI_AIRCRAFTTYPE) {
				bld_type = RTTI_AIRCRAFTTYPE;
				factory = Factories.Raw_Ptr(housep->AircraftFactory);
			}
			if (housep->InfantryFactory != -1 && Class->ToBuild==RTTI_INFANTRYTYPE) {
				bld_type = RTTI_INFANTRYTYPE;
				factory = Factories.Raw_Ptr(housep->InfantryFactory);
			}
			if (housep->UnitFactory != -1 && Class->ToBuild==RTTI_UNITTYPE) {
				bld_type = RTTI_UNITTYPE;
				factory = Factories.Raw_Ptr(housep->UnitFactory);
			}
			if (housep->BuildingFactory != -1 && Class->ToBuild==RTTI_BUILDINGTYPE) {
				bld_type = RTTI_BUILDINGTYPE;
				factory = Factories.Raw_Ptr(housep->BuildingFactory);
			}
			if (housep->SpecialFactory != -1 && Class->ToBuild==RTTI_SPECIAL) {
				bld_type = RTTI_SPECIAL;
			}

			if (bld_type != RTTI_NONE) {
				if (factory) {
					TechnoClass * object = factory->Get_Object();
					IsInLimbo = true;
					if (object && !object->Techno_Type_Class()->Who_Can_Build_Me(true, false, housep->Class->House)) {
						housep->Abandon_Production(bld_type);
					}
					IsInLimbo = false;
				}
			}
		}
#endif

		/*
		**	This could be a building that builds. If so, then the sidebar may need adjustment.
		** Set IsInLimbo to true to "fool" the sidebar into knowing that this building
		** isn't available.  Set it back to false so the rest of the Limbo code works.
		** Otherwise, the sidebar won't properly remove non-available buildables.
		*/
		if (IsOwnedByPlayer && !ScenarioInit) {
			IsInLimbo = true;
			Map.Recalc();
			IsInLimbo = false;
		}
#ifdef NEVER
		if (!House->IsHuman) {
			Update_Specials();
		}
#endif

	}
	return(TechnoClass::Limbo());
}


/***********************************************************************************************
 * BuildingClass::Fire_Coord -- Calculates the origin point for projectiles fired.             *
 *                                                                                             *
 *    This routine is used to determine where a projectile would appear if this building       *
 *    were to fire. The location usually depends on the current rotation setting of the        *
 *    turret or else on the direction of the target that will be fired upon.                   *
 *                                                                                             *
 * INPUT:   which    -- Which weapon to use in the attack. 0=primary, 1=secondary.             *
 *                                                                                             *
 *          forrange -- if true, the facing will always be assumed to be towards the given     *
 *                      coordinates. This is used to perform facing-independent range checks.  *
 *                                                                                             *
 *          coords   -- The coordinates to face when calculating the fire coords. Only used    *
 *                      when forrange is true.                                                 *
 *                                                                                             *
 * OUTPUT:  Returns with coordinate that the projectile should appear at if the building       *
 *          were to fire.                                                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/24/1994 JLB : Created.                                                                 *
 *   09/04/2025 MM  : Added arg to correctly calculate range to target regardless of facing.   *
 *=============================================================================================*/
COORDINATE BuildingClass::Fire_Coord(int which, bool forrange, COORDINATE coords) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("COORDINATE BuildingClass::Fire_Coord(int which, bool forrange, COORDINATE coords) const");
#endif
	Validate();
	// Nyerguds's C&C Patch Project v1.04: Fire_Coord for range checks now ignores facing.
	// Allow getting the fire coords for any given target to correctly calculate range.
	COORDINATE coord = Center_Coord();
	int barrellen = 0;

	/*
	**	Make adjustments to the firing coordinate to account for turret
	**	position. This depends on building type and turret facing.
	*/
	DirType barreldir;
	if (forrange) {
		barreldir = ::Direction(Coord, coords);
	} else if (!Class->IsTurretEquipped) {
	// Guard Towers automatically face the current target.
		barreldir = ::Direction(Coord, As_Coord(TarCom));
	} else {
		barreldir = PrimaryFacing.Current();
	}
	// For range calculations, remove the north shift
	if (Class->WeaponOffset && !forrange) {
		coord = Coord_Move(coord, DIR_N, Class->WeaponOffset);
	}
	if (!forrange && Class->Type == STRUCT_OBELISK) {
		coord = Coord_Move(coord, DIR_W, 0x0024);
	}
	if (which == 0) {
		barrellen = Class->BarrelLengthPrimary;
	} else {
		barrellen = Class->BarrelLengthSecondary;
	}
	if (barrellen) {
		coord = Coord_Move(coord, barreldir, barrellen);
	}
	return(coord);
}


/***********************************************************************************************
 * BuildingClass::Greatest_Threat -- Searches for target that building can fire upon.          *
 *                                                                                             *
 *    This routine intercepts the Greatest_Threat function so that it can add the ability      *
 *    to search for ground targets, if this isn't a SAM site.                                  *
 *                                                                                             *
 * INPUT:   threat   -- The base threat control value. Typically, it might be THREAT_RANGE     *
 *                      or THREAT_NORMAL.                                                      *
 *                                                                                             *
 * OUTPUT:  Returns with a suitable target. If none could be found, then TARGET_NONE is        *
 *          returned instead.                                                                  *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/01/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
TARGET BuildingClass::Greatest_Threat(ThreatType threat) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("TARGET BuildingClass::Greatest_Threat(ThreatType threat) const");
#endif
	Validate();
	if (*this != STRUCT_SAM) {
		threat = threat | (THREAT_INFANTRY|THREAT_BOATS|THREAT_VEHICLES|THREAT_RANGE);

		if (!House->IsHuman) {
			threat = threat | THREAT_BUILDINGS;
		}
//		threat = threat & ~THREAT_AIR;
	} else {
		threat = threat | THREAT_AREA;
	}

	if (Class->Primary != WEAPON_NONE && BulletTypeClass::As_Reference(Weapons[Class->Primary].Fires).IsAntiAircraft) {
		threat = threat | THREAT_AIR;
	}
	return(TechnoClass::Greatest_Threat(threat));
}


/***********************************************************************************************
 * BuildingClass::Grand_Opening -- Handles construction completed special operations.          *
 *                                                                                             *
 *    This routine is called when construction has finished. Typically, this enables           *
 *    new production options for factories.                                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/08/1995 JLB : Created.                                                                 *
 *   06/13/1995 JLB : Added helipad.                                                           *
 *=============================================================================================*/
void BuildingClass::Grand_Opening(bool captured)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Grand_Opening(bool captured)");
#endif
	Validate();

	/*
	**	Adjust the owning house according to the power, drain, and Tiberium capacity that
	**	this building has.
	*/
	House->Adjust_Drain(Class->Drain);
	House->Adjust_Capacity(Class->Capacity);
	House->IsRecalcNeeded = true;

	/*	SPECIAL CASE:
	**	Refineries get a free harvester. Add a harvester to the reinforcement list
	**	at this time.
	*/
	if (*this == STRUCT_REFINERY && !ScenarioInit && !captured && !Debug_Map && (!House->IsHuman || PurchasePrice == 0 || PurchasePrice > Class->Raw_Cost())) {
		CELL cell = Coord_Cell(Adjacent_Cell(Center_Coord(), DIR_SW));
//		if (!Map[cell].Cell_Unit()) {
			UnitClass * unit = new UnitClass(UNIT_HARVESTER, House->Class->House);
			if (unit) {
				// A spawned harvester is never a lemon.
				unit->IsALemon = false;
				/*
				**	Try to place down the harvesters. If it could not be placed, then try
				**	to place it in a nearby location.
				*/
				if (!unit->Unlimbo(Cell_Coord(cell), DIR_SW)) {
					cell = Nearby_Location(unit);

					/*
					**	If the harvester could still not be placed, then refund the money
					**	to the owner and then bail.
					*/
					if (!unit->Unlimbo(Cell_Coord(cell), DIR_SW)) {
						House->Refund_Money(unit->Class->Cost_Of());
						delete unit;
					}
				}
			} else {

				/*
				**	If the harvester could not be created in the first place, then give
				**	the full refund price to the owning player.
				*/
				House->Refund_Money(UnitTypeClass::As_Reference(UNIT_HARVESTER).Cost_Of());
			}
		}
//	}

	/*
	**	Helicopter pads get a free attack helicopter.
	*/
	if (*this == STRUCT_HELIPAD && !captured && (!House->IsHuman || PurchasePrice == 0 || PurchasePrice > Class->Raw_Cost())) {
		ScenarioInit++;
		AircraftClass * air = 0;
		if (House->ActLike == HOUSE_GOOD) {
			air = new AircraftClass(AIRCRAFT_ORCA, House->Class->House);
		} else {
			air = new AircraftClass(AIRCRAFT_HELICOPTER, House->Class->House);
		}
		if (air) {
			air->Altitude = 0;
			if (air->Unlimbo(Docking_Coord(), air->Pose_Dir())) {
				air->Assign_Mission(MISSION_GUARD);
				air->Transmit_Message(RADIO_HELLO, this);
				Transmit_Message(RADIO_TETHER);
			}
		}
		ScenarioInit--;
	}
}


/***********************************************************************************************
 * BuildingClass::Repair -- Initiates or terminates the repair process.                        *
 *                                                                                             *
 *    This routine will start, stop, or toggle the repair process. When a building repairs, it *
 *    occurs incrementally over time.                                                          *
 *                                                                                             *
 * INPUT:   control  -- Determines how to control the repair process.                          *
 *                      0: Turns repair process off (if it was on).                            *
 *                      1: Turns repair process on (if it was off).                            *
 *                      -1:Toggles repair process to other state.                              *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Repair(int control)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Repair(int control)");
#endif
	Validate();
	switch (control) {
		case -1:
			IsRepairing = (IsRepairing == false);
			break;

		case 1:
			if (IsRepairing) return;
			IsRepairing = true;
			break;

		case 0:
			if (!IsRepairing) return;
			IsRepairing = false;
			break;
	}

	/*
	**	At this point, we know that the repair state has changed. Perform
	**	appropriate action.
	*/
	VocType sound = VOC_NONE;
	VoxType response = VOX_NONE;
	if (IsRepairing) {
		if (Strength == Class->MaxStrength) {
			sound = VOC_SCOLD;
		} else {
			Clicked_As_Target();
			if (House->Available_Money() < Class->Repair_Cost()) {
				IsRepairing = false;
				sound = VOC_SCOLD;
				response = VOX_NEED_MO_MONEY;
			} else {
				sound = VOC_BUTTON;
				response = VOX_REPAIRING;
				IsWrenchVisible = true;
			}
			if (IsOwnedByPlayer && response != VOX_NONE && !Options.NoRepairAnnounce) {
				Speak(response);
			}
		}
	} else {
		sound = VOC_BUTTON;
	}
	if (IsOwnedByPlayer) {
		Sound_Effect(sound, Coord);
	}
}


/***********************************************************************************************
 * BuildingClass::Sell_Back -- Controls the sell back (demolish) operation.                    *
 *                                                                                             *
 *    This routine will initiate or stop the sell back process for a building. It is called    *
 *    when the player clicks on a building when the sell mode is active.                       *
 *                                                                                             *
 * INPUT:   control  -- The action to perform. 0 = turn deconstruction off, 1 = deconstruct,   *
 *                      -1 = toggle deconstruction state.                                      *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Sell_Back(int control)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Sell_Back(int control)");
#endif
	Validate();
	if (Class->Get_Buildup_Data()) {
		bool decon = false;
		switch (control) {
			case -1:
				decon = (Mission != MISSION_DECONSTRUCTION);
				break;

			case 1:
				if (Mission == MISSION_DECONSTRUCTION) return;
				decon = true;
				break;

			case 0:
				if (Mission != MISSION_DECONSTRUCTION) return;
				decon = false;
				break;
		}

		/*
		**	At this point, we know that the repair state has changed. Perform
		**	appropriate action.
		*/
		if (decon) {
//			Transmit_Message(RADIO_RUN_AWAY);
//			Transmit_Message(RADIO_OVER_OUT);
			Assign_Mission(MISSION_DECONSTRUCTION);
			if (IsOwnedByPlayer) {
				Clicked_As_Target();
			}
		}
		if (IsOwnedByPlayer) {
			Sound_Effect(VOC_BUTTON);
		}
	}
}


/***********************************************************************************************
 * BuildingClass::What_Action -- Determines action to perform if click on specified object.    *
 *                                                                                             *
 *    This routine will determine what action to perform if the mouse was clicked on the       *
 *    object specified. This determination is used to control the mouse imagery and the        *
 *    function process when the mouse button is pressed.                                       *
 *                                                                                             *
 * INPUT:   object   -- Pointer to the object that, if clicked on, will control what action    *
 *                      is to be performed.                                                    *
 *                                                                                             *
 * OUTPUT:  Returns with the ActionType that will occur if the mouse is clicked over the       *
 *          object specified while the building is currently selected.                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/18/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
ActionType BuildingClass::What_Action(ObjectClass * object) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ActionType BuildingClass::What_Action(ObjectClass * object) const");
#endif
	Validate();
	ActionType action = TechnoClass::What_Action(object);

	if (action == ACTION_SELF) {
		if (Class->IsFactory && IsOwnedByPlayer) {
			if (Class->ToBuild != RTTI_NONE) {
				int factories = House->Get_Factories(Class->ToBuild);
				if (factories < 2) {
					action = ACTION_NONE;
				}
			} else {
					action = ACTION_NONE;
					StructType thistype = this->Class->Type;
					// Nyerguds's C&C Patch Project v1.04: Allow assigning a primary to non-producing buildings.
					/*
					**	If the building has IsFactory enabled, but has no ToBuild set, allow setting it as Leader
					**	if at least one other building of the same House and the same type exists.
					**	This means some other game logic could do something with non-production buildings marked
					**	as IsFactory. Currently no such functionality exists, but it can be added.
					*/
					for (int index = 0; index < Buildings.Count(); ++index) {
						BuildingClass * obj = Buildings.Ptr(index);
						if (obj && obj != this && !obj->IsInLimbo && obj->House == House && obj->Class->Type == thistype) {
							action = ACTION_SELF;
							break;
						}
					}
			}

		} else {
			action = ACTION_NONE;
		}
	}

	/*
	**	Don't allow targeting of SAM sites, even if the CTRL key
	**	is held down.
	*/
	if ((action == ACTION_ATTACK || action == ACTION_ATTACK_NOW) && *this == STRUCT_SAM) {
		action = ACTION_NONE;
	}

	if (action == ACTION_MOVE) {
		action = ACTION_NONE;
	}

	return(action);
}


/***********************************************************************************************
 * BuildingClass::What_Action -- Determines what action will occur.                            *
 *                                                                                             *
 *    This routine examines the cell specified and returns with the action that will be        *
 *    performed if that cell were clicked upon while the building is selected.                 *
 *                                                                                             *
 * INPUT:   cell  -- The cell to examine.                                                      *
 *                                                                                             *
 * OUTPUT:  Returns the ActionType that indicates what should occur if the mouse is clicked    *
 *          on this cell.                                                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/18/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
ActionType BuildingClass::What_Action(CELL cell) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("ActionType BuildingClass::What_Action(CELL cell) const");
#endif
	Validate();
	ActionType action = TechnoClass::What_Action(cell);

	if (action == ACTION_MOVE) {
		action = ACTION_NONE;
	}

	/*
	**	Don't allow targeting of SAM sites, even if the CTRL key
	**	is held down.
	*/
	if ((action == ACTION_ATTACK || action == ACTION_ATTACK_NOW) && *this == STRUCT_SAM) {
		action = ACTION_NONE;
	}

	return(action);
}


/***********************************************************************************************
 * BuildingClass::Begin_Mode -- Begins an animation mode for the building.                     *
 *                                                                                             *
 *    This routine will start the building animating. This animation will loop indefinately    *
 *    until explicitly stopped.                                                                *
 *                                                                                             *
 * INPUT:   bstate   -- The animation state to initiate.                                       *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   The buliding graphic state will reflect the first stage of this animation the   *
 *             very next time it is rendered.                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *   07/02/1995 JLB : Uses normalize animation rate where applicable.                          *
 *=============================================================================================*/
void BuildingClass::Begin_Mode(BStateType bstate)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Begin_Mode(BStateType bstate)");
#endif
	Validate();
	QueueBState = bstate;
	if (BState == BSTATE_NONE || bstate == BSTATE_CONSTRUCTION || ScenarioInit) {
		BState = bstate;
		QueueBState = BSTATE_NONE;
		BuildingTypeClass::AnimControlType const * ctrl = Fetch_Anim_Control();

		int rate = ctrl->Rate;
		if (Class->IsRegulated && bstate != BSTATE_CONSTRUCTION) {
			rate = Options.Normalize_Delay(rate);
		}
		Set_Rate(rate);
		Set_Stage(ctrl->Start);
	}
}


/***********************************************************************************************
 * BuildingClass::Read_INI -- Reads buildings from INI file.                                   *
 *                                                                                             *
 *    This is the basic scenario initialization of building function. It                       *
 *    is called when reading the scenario startup INI file and it handles                      *
 *    creation of all specified buildings.                                                     *
 *                                                                                             *
 *    INI entry format:                                                                        *
 *      Housename, Typename, Strength, Cell, Facing, Triggername                               *
 *                                                                                             *
 * INPUT:   buffer   -- Pointer to the loaded INI file data.                                   *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Read_INI(char *buffer)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Read_INI(char *buffer)");
#endif
	BuildingClass			*b;			// Working unit pointer.
	char						*tbuffer;	// Accumulation buffer of unit IDs.
	HousesType				bhouse;		// Building house.
	StructType				classid;		// Building type.
	int						len;			// Size of data in buffer.
	CELL						cell;			// Cell of building.
	char						buf[128];
	char						*trigname;	// building's trigger's name

	len = strlen(buffer) + 2;
	tbuffer = buffer + len;

	/*
	**	Read the entire building INI section into HIDBUF
	*/
	WWGetPrivateProfileString(INI_Name(), NULL, NULL, tbuffer, ShapeBufferSize-len, buffer);

	while (*tbuffer != '\0') {

		/*
		**	Get a building entry.
		*/
		WWGetPrivateProfileString(INI_Name(), tbuffer, NULL, buf, sizeof(buf)-1, buffer);

		/*
		**	1st token: house name.
		*/
		bhouse = HouseTypeClass::From_Name(strtok(buf, ","));

		/*
		**	2nd token: building name.
		*/
		classid = BuildingTypeClass::From_Name(strtok(NULL, ","));

		if (bhouse != HOUSE_NONE && classid != STRUCT_NONE) {
			int	strength;
			DirType facing;

			/*
			**	3rd token: strength.
			*/
			strength = atoi(strtok(NULL, ","));

			/*
			**	4th token: cell #.
			*/
			cell = atoi(strtok(NULL, ","));

			/*
			**	5th token: facing.
			*/
			facing = (DirType)atoi(strtok(NULL, ","));

			/*
			**	6th token: triggername (can be NULL).
			*/
			trigname = strtok(NULL,",");

			b = new BuildingClass(classid, bhouse);
			if (b) {
				if (b->Unlimbo(Cell_Coord(cell), facing)) {
					strength = MAX(0, MIN(strength, 0x100));
					// Nyerguds's C&C Patch Project v1.04: Pre-placed oil derricks can have flame spout.
					// Oil Derricks placed down as damaged will have their flame spout animation.
					if (strength < 0x80 && classid == STRUCT_PUMP) {
						b->Flame_Spout();
					}
					int max = b->Class->MaxStrength;
					int actual = Fixed_To_Cardinal(max, strength);
					b->Strength = MAX(1, MIN(actual, max));
					b->IsALemon = false;
					b->Trigger = TriggerClass::As_Pointer(trigname);
					if (b->Trigger) {
						b->Trigger->AttachCount++;
					}
				} else {

					/*
					**	If the building could not be unlimboed on the map, then this indicates
					**	a serious error. Delete the building.
					*/
					delete b;
				}
			}
		}
		tbuffer += strlen(tbuffer)+1;
	}
}


/***********************************************************************************************
 * BuildingClass::Write_INI -- Writes all building data to an INI file.                        *
 *                                                                                             *
 *    This routine is used to write the buildings into an INI file. It is necessary for the    *
 *    scenario editor save game option.                                                        *
 *                                                                                             *
 *    INI entry format:                                                                        *
 *      Housename, Typename, Strength, Cell, Facing, Triggername                               *
 *                                                                                             *
 * INPUT:   buffer   -- The buffer that holds the INI data.                                    *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/28/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
#ifdef SCENARIO_EDITOR
void BuildingClass::Write_INI(char *buffer)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Write_INI(char *buffer)");
#endif
	int			index;
	char			uname[10];
	char			buf[127];
	char			*tbuffer;		// Accumulation buffer of unit IDs.

	/*
	**	First, clear out all existing building data from the ini file.
	*/
	tbuffer = buffer + strlen(buffer) + 2;
	WWGetPrivateProfileString(INI_Name(), NULL, NULL, tbuffer, ShapeBufferSize-strlen(buffer), buffer);
	while (*tbuffer != '\0') {
		WWWritePrivateProfileString(INI_Name(), tbuffer, NULL, buffer);
		tbuffer += strlen(tbuffer)+1;
	}

	/*
	**	Write the data out.
	*/
	for (index = 0; index < Buildings.Count(); index++) {
		BuildingClass * building;

		building = Buildings.Ptr(index);
		if (!building->IsInLimbo) {

			sprintf(uname, "%03d", index);
			sprintf(buf, "%s,%s,%d,%u,%d,%s",
				building->House->Class->IniName,
				building->Class->IniName,
				building->Health_Ratio(),
				Coord_Cell(building->Coord),
				building->PrimaryFacing.Current(),
				building->Trigger ? building->Trigger->Get_Name() : "None"
				);
			WWWritePrivateProfileString(INI_Name(), uname, buf, buffer);
		}
	}
}
#endif // SCENARIO_EDITOR


/***********************************************************************************************
 * BuildingClass::As_Target -- Convert the building into a target value.                       *
 *                                                                                             *
 *    Use this routine to take the building and convert it into a target number.               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the target number for this building.                                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/10/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
TARGET BuildingClass::As_Target(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("TARGET BuildingClass::As_Target(void) const");
#endif
	Validate();
	return(Build_Target(KIND_BUILDING, Buildings.ID(this)));
}


/***********************************************************************************************
 * BuildingClass::Center_Coord -- Fetches the center coordinate for the building.              *
 *                                                                                             *
 *    This routine is used to set the center coordinate for this building.                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the coordinate for the center location for the building.              *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/10/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
COORDINATE BuildingClass::Center_Coord(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("COORDINATE BuildingClass::Center_Coord(void) const");
#endif
	Validate();
	return(Coord_Add(Coord, Class->Center));
}


COORDINATE BuildingClass::Docking_Coord(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("COORDINATE BuildingClass::Docking_Coord(void) const");
#endif
	Validate();
	if (*this == STRUCT_HELIPAD) {
		return(Coord_Add(Coord, XYP_COORD(24, 18)));
	}
	if (*this == STRUCT_AIRSTRIP) {
		return(Coord_Add(Coord, XYP_COORD(18, 30)));
	}
	return(TechnoClass::Docking_Coord());
}


/***********************************************************************************************
 * BuildingClass::Target_Coord -- Fetches the coordinate if this building is a target.         *
 *                                                                                             *
 *    When the coordinate to use when firing at this building is needed, this routine will     *
 *    provide it. Normally this just returns the center of the building, but if the cell of    *
 *    that center point is not occupied by the building, a better one is found.                *
 *    Target_Coord - Created for Nyerguds's C&C Patch Project v1.04.                           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the coordinate to fire at if this object is a target.                 *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   20/08/2025 MM : Created.                                                                  *
 *=============================================================================================*/
COORDINATE BuildingClass::Target_Coord() const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("COORDINATE BuildingClass::Target_Coord() const");
#endif
	return(Coord_Add(Coord, Class->TargetCenter));
}


/***********************************************************************************************
 * BuildingClass::Can_Fire -- Determines if this building can fire.                            *
 *                                                                                             *
 *    Use this routine to see if the building can fire its weapon.                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:   target   -- The target that firing upon is desired.                                *
 *                                                                                             *
 *          which    -- Which weapon to use when firing. 0=primary, 1=secondary.               *
 *                                                                                             *
 * OUTPUT:  Returns with the fire possibility code. If firing is allowed, then FIRE_OK is      *
 *          returned. Other cases will result in appropriate fire code value that indicates    *
 *          why firing is not allowed.                                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/03/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
FireErrorType BuildingClass::Can_Fire(TARGET target, int which) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("FireErrorType BuildingClass::Can_Fire(TARGET target, int which) const");
#endif
	Validate();
	FireErrorType canfire = TechnoClass::Can_Fire(target, which);

	if (canfire == FIRE_OK) {

		/*
		**	Double check to make sure that the facing is roughly toward
		**	the target. If the difference is too great, then firing is
		**	temporarily postponed.
		*/
		if (Class->IsTurretEquipped) {
			/*
			**	If the turret is rotating then firing must be delayed.
			*/
			if (PrimaryFacing.Is_Rotating()) {
				return(FIRE_ROTATING);
			}

			int diff = PrimaryFacing.Difference(Direction(TarCom));
			if (ABS(diff) > 8) {
				return(FIRE_FACING);
			}
		}

		/*
		**	Advanced guard towers need power to fire.
		*/
		if (*this == STRUCT_ATOWER && House->Power_Fraction() < 0x0100) {
			return(FIRE_BUSY);
		}

		/*
		** If an obelisk can fire, check the state of charge.  If it isn't charging
		** up, start it charging up and return FIRE_BUSY.  If it is charging but
		** isn't done yet, return FIRE_BUSY.  If it's done charging, stop the
		** charging process, clear the stage timer, and return FIRE_OK.
		*/
		if (Class->Primary == WEAPON_OBELISK_LASER && !IsCharged) {
			return(FIRE_BUSY);
		}
	}
	return(canfire);
}


/***********************************************************************************************
 * BuildingClass::Toggle_Primary -- Toggles the primary factory state.                         *
 *                                                                                             *
 *    This routine will change the primary factory state of this building. The primary         *
 *    factory is the one that units will be produced from (by default).                        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Is this building NOW the primary factory?                                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/03/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool BuildingClass::Toggle_Primary(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool BuildingClass::Toggle_Primary(void)");
#endif
	Validate();
	if (IsLeader) {
		IsLeader = false;
	} else {
		for (int index = 0; index < Buildings.Count(); index++) {
			BuildingClass * building = Buildings.Ptr(index);

			if (!building->IsInLimbo && building->Owner() == Owner() && building->Class->ToBuild == Class->ToBuild) {
				building->IsLeader = false;
			}
		}
		IsLeader = true;
		if (House == PlayerPtr) {
			Speak(VOX_PRIMARY_SELECTED);
		}
	}
	Mark(MARK_CHANGE);
	return(IsLeader);
}


/***********************************************************************************************
 * BuildingClass::Captured -- Captures the building.                                           *
 *                                                                                             *
 *    This routine will change the owner of the building. It handles updating any related      *
 *    game systems as a result. Factories are the most prone to have great game related        *
 *    consequences when captured. This could also affect the sidebar and building ownership.   *
 *                                                                                             *
 * INPUT:   newowner -- Pointer to the house that is now the new owner.                        *
 *                                                                                             *
 * OUTPUT:  Was the capture attempt successful?                                                *
 *                                                                                             *
 * WARNINGS:   Capturing could fail if the house is already owned by the one specified or      *
 *             the building isn't allowed to be captured.                                      *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/03/1995 JLB : Created.                                                                 *
 *   07/05/1995 JLB : Fixed production problem with capturing enemy buildings.                 *
 *=============================================================================================*/
bool BuildingClass::Captured(HouseClass * newowner)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool BuildingClass::Captured(HouseClass * newowner)");
#endif
	Validate();
	if (Can_Capture() && newowner != House) {
		// Only announce in singleplayer if the player has seen it, or if the player is involved.
		if ((GameToPlay == GAME_NORMAL && IsDiscoveredByPlayer) || House == PlayerPtr || newowner == PlayerPtr) {
			switch (House->ActLike) {
				case HOUSE_GOOD:
					Speak(VOX_GDI_CAPTURED);
					break;

				case HOUSE_BAD:
					Speak(VOX_NOD_CAPTURED);
					break;
			}
		}
		if (House == PlayerPtr || newowner == PlayerPtr) {
			Map.PowerClass::IsToRedraw = true;
		}
		// Nyerguds's C&C Patch Project v1.04: Always do radar refresh for captures.
		Map.Flag_To_Redraw(true);

		/*
		** Add this building to the list of buildings captured this game. For internet stats purposes
		*/
		if (GameToPlay == GAME_INTERNET){
			newowner->CapturedBuildings->Increment_Unit_Total(Class->Type);
		}

		House->Adjust_Power(-Power_Output());
		LastStrength = 0;
		House->Adjust_Drain(-Class->Drain);
		int booty = House->Adjust_Capacity(-Class->Capacity, true);

		/*
		**	If there is something loaded, then it gets captured as well.
		*/
		TechnoClass * tech = Attached_Object();
		if (tech) tech->Captured(newowner);

		/*
		**	If something isn't technically attached, but is sitting on this
		**	building for another reason (e.g., helicopter on helipad), then it
		**	gets captured as well.
		*/
		tech = Contact_With_Whom();
		if (tech) {
			if (Transmit_Message(RADIO_NEED_TO_MOVE) == RADIO_ROGER && ::Distance(tech->Center_Coord(), Docking_Coord()) < 0x0040) {
				tech->Captured(newowner);
			} else {
				Transmit_Message(RADIO_RUN_AWAY);
				Transmit_Message(RADIO_OVER_OUT);
			}
		}

		/*
		**	Decrement the factory counter for the original owner.
		*/
		switch (Class->ToBuild) {
			case RTTI_UNITTYPE:
				House->UnitFactories--;
				break;

			case RTTI_INFANTRYTYPE:
				House->InfantryFactories--;
				break;

			case RTTI_BUILDINGTYPE:
				House->BuildingFactories--;
				break;

			case RTTI_AIRCRAFTTYPE:
				House->AircraftFactories--;
				break;

			default:
				break;
		}

#ifdef NEVER
		if (IsOwnedByPlayer && !ScenarioInit) {
			Map.Recalc();
		}
		if (!House->IsHuman) {
			Update_Specials();
		}
#endif

		/*
		**	Flag that both owners now need to update their buildable lists.
		*/
		House->IsRecalcNeeded = true;
		newowner->IsRecalcNeeded = true;

		// Store these to potentially spawn mission target.
		bool capturedbefore = IsCaptured;
		HousesType oldowner = House->Class->House;

		IsCaptured = true;
		TechnoClass::Captured(newowner);

		SmudgeType bib;
		CELL cell = Coord_Cell(Coord);
		if (Class->Bib_And_Offset(bib, cell)) {
			SmudgeClass * smudge = new SmudgeClass(bib);
			if (smudge) {
				smudge->Disown(cell);
				delete smudge;
			}
			new SmudgeClass(bib, Cell_Coord(cell), House->Class->House);
		}

		/*
		**	Increment the factory count for the new owner.
		*/
		switch (Class->ToBuild) {
			case RTTI_UNITTYPE:
				House->UnitFactories++;
				break;

			case RTTI_INFANTRYTYPE:
				House->InfantryFactories++;
				break;

			case RTTI_BUILDINGTYPE:
				House->BuildingFactories++;
				break;

			case RTTI_AIRCRAFTTYPE:
				House->AircraftFactories++;
				break;

			default:
				break;
		}

		IsRepairing = false;
		Grand_Opening(true);

		// Nyerguds's C&C Patch Project v1.04: Fix tiberium transfer on capture.
		// Only give back the tiberium after Grand_Opening, so the receiving House's
		// capacity is updated to include the new storage space.
		House->Harvested(booty);

		Mark(MARK_CHANGE);

		/*
		**	Perform a look operation when captured if it was the player
		**	that performed the capture.
		*/
		if (House == PlayerPtr) {
			Look(false);
		}

		/*
		**	If this building needs to spawn infantry, do it here.
		**	However, don't allow spawning infantry from multiple captures.
		*/
		if (!capturedbefore) {
			Spawn_Mission_Target(NULL, House->Class->House, true, oldowner);
		}
		/*
		**	Something was captured. Re-check if placement needs to be updated.
		**	This is already done in TechnoClass, but needs to be repeated here
		**	to account for the bib changing ownership.
		*/
		Map.Recheck_Placement();

		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * BuildingClass::Sort_Y -- Returns the building coordinate used for sorting.                  *
 *                                                                                             *
 *    The coordinate value returned from this function should be used for sorting purposes.    *
 *    It has special offset adjustment applied so that vehicles don't overlap (as much).       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with a coordinate value suitable to be used for sorting.                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/23/1995 JLB : Created.                                                                 *
 *   06/19/1995 JLB : Handles buildings that come with bibs built-in.                          *
 *=============================================================================================*/
COORDINATE BuildingClass::Sort_Y(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("COORDINATE BuildingClass::Sort_Y(void) const");
#endif
	Validate();
	if (*this == STRUCT_REPAIR) {
		return(Coord);
	}
	if (*this == STRUCT_BARRACKS /*|| *this == STRUCT_POWER*/) {
		return(Center_Coord());
	}
	if (*this == STRUCT_REFINERY) {
		return(Center_Coord());
	}
	return(Coord_Add(Center_Coord(), XY_Coord(0, (Class->Height()*256)/3)));
}


/***********************************************************************************************
 * BuildingClass::Can_Enter_Cell -- Determines if building can be placed down.                 *
 *                                                                                             *
 *    This routine will determine if the building can be placed down at the location           *
 *    specified.                                                                               *
 *                                                                                             *
 * INPUT:   cell  -- The cell to examine. This is usually the cell of the upper left corner    *
 *                   of the building if it were to be placed down.                             *
 *                                                                                             *
 * OUTPUT:  Returns with the move legality value for placement at the location specified. This *
 *          will either be MOVE_OK or MOVE_NO.                                                 *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
MoveType BuildingClass::Can_Enter_Cell(CELL cell, FacingType) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("MoveType BuildingClass::Can_Enter_Cell(CELL cell, FacingType) const");
#endif
	Validate();
	return(Class->Legal_Placement(cell, *House) ? MOVE_OK : MOVE_NO);
}

/***********************************************************************************************
 * BuildingClass::Flame_Spout -- makes the oil derrick spawn the flame spout anim              *
 *                                                                                             *
 *    This routine is called if the Oil Derrick is supposed to catch on fire.                  *
 *    BuildingClass::Flame_Spout - Created for Nyerguds's C&C Patch Project v1.04.             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/17/2025 MM  : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Flame_Spout(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Flame_Spout(void)");
#endif
	Validate();
	if (*this == STRUCT_PUMP && !Has_Attached_Anim(this, ANIM_OILFIELD_BURN, true)) {
		AnimClass *anim = new AnimClass(ANIM_OILFIELD_BURN, Coord_Add(Coord, 0x00400130L), 1);
		if (anim) {
			anim->Attach_To(this);
		}
	}
}

/***********************************************************************************************
 * BuildingClass::Flame_Out -- Makes the oil derrick's flame spout anim vanish                 *
 *                                                                                             *
 *    This routine is called if the Oil Derrick is no longer supposed to be on fire.           *
 *    BuildingClass::Flame_Out - Created for Nyerguds's C&C Patch Project v1.04.               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/17/2025 MM  : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Flame_Out(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Flame_Out(void)");
#endif
	Validate();
	if (*this == STRUCT_PUMP) {
		// This instantly kills the animation. There's no point in letting the loop
		// play out, since it doesn't have a graceful end point anyway.
		Shorten_Attached_Anims(this, ANIM_OILFIELD_BURN);
	}
}

/***********************************************************************************************
 * BuildingClass::Can_Demolish -- Can the player demolish (sell back) the building?            *
 *                                                                                             *
 *    Determines if the player can sell this building. Selling is possible if the building     *
 *    is not currently in construction or deconstruction animation.                            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Can the building be demolished at this time?                                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *   07/01/1995 JLB : If there is no buildup data, then the building can't be sold.            *
 *   07/17/1995 JLB : Cannot sell a refinery that has a harvester attached.                    *
 *=============================================================================================*/
bool BuildingClass::Can_Demolish(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool BuildingClass::Can_Demolish(void) const");
#endif
	Validate();
	if (Class->IsUnsellable) return(false);
	if (Class->Get_Buildup_Data() && BState != BSTATE_CONSTRUCTION && !Mission != MISSION_DECONSTRUCTION && Mission != MISSION_CONSTRUCTION) {
		if (*this == STRUCT_REFINERY && Is_Something_Attached()) return(false);
		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * ObjectClass::Can_Capture -- Queries whether this object can be captured by other players.   *
 *                                                                                             *
 *    This routine is used to determine if this object can be taken over by a different        *
 *    player. Typically, this applied to military buildings that aren't fortified.             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Can this object be captured? Typically, the answer is no.                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/04/2025 MM : Copied from Remaster code, with added support for "Player Enters" event.  *
 *=============================================================================================*/
bool BuildingClass::Can_Capture(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool BuildingClass::Can_Capture(void) const");
#endif
	bool can_capture = Class->IsCaptureable && Mission != MISSION_DECONSTRUCTION;

	// Nyerguds's C&C Patch Project v1.04: Triggers override capturability.
	// Override capturable state if this building has any type of capture trigger
	if (GameToPlay == GAME_NORMAL) {
		if (Trigger != NULL && (Trigger->Action == TriggerClass::ACTION_WINLOSE || Trigger->Event == EVENT_PLAYER_ENTERED)) {
			can_capture = true;
		}
	}

	return(can_capture);
}


/***********************************************************************************************
 * BuildingClass::Mission_Guard -- Handles guard mission for combat buildings.                 *
 *                                                                                             *
 *    Buildings that can attack are given this mission. They will wait until a suitable target *
 *    comes within range and then launch into the attack mission. Buildings that have no       *
 *    weaponry will just sit in this routine forever.                                          *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before this routine will be called *
 *          again.                                                                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int BuildingClass::Mission_Guard(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Mission_Guard(void)");
#endif
	Validate();
	/*
	**	If this building has a weapon, then search for a target to attack. When
	**	a target is found, switch into attack mode to deal with the threat.
	*/
	if (Class->Primary != WEAPON_NONE) {

		/*
		**	Weapon equipped buildings are ALWAYS ready to launch into another mission if
		**	they are sitting around in guard mode.
		*/
		IsReadyToCommence = true;

		/*
		**	If there is no target available, then search for one.
		*/
		if (!Target_Legal(TarCom)) {
			ThreatType threat = THREAT_NORMAL;
			Assign_Target(Greatest_Threat(threat));
		}

		/*
		**	There is a valid target. Switch into attack mode right away.
		*/
		if (Target_Legal(TarCom)) {
			Assign_Mission(MISSION_ATTACK);
			return(1);
		}
	} else {

		/*
		**	This is the very simple state machine that basically does
		**	nothing. This is the mode that non weapon equipped buildings
		**	are normally in.
		*/
		enum {
			INITIAL_ENTRY,
			IDLE
		};
		switch (Status) {
			case INITIAL_ENTRY:
				Begin_Mode(BSTATE_IDLE);
				Status = IDLE;
				break;

			case IDLE:
				/*
				**	Special case to break out of guard mode if this is a repair
				**	facility and there is a customer waiting at the grease pit.
				*/
				if (*this == STRUCT_REPAIR &&
					In_Radio_Contact() &&
					Contact_With_Whom()->Is_Techno() &&
					((TechnoClass *)Contact_With_Whom())->Mission == MISSION_ENTER &&
					Distance(Contact_With_Whom()) < 0x0040 &&
					Transmit_Message(RADIO_NEED_TO_MOVE) == RADIO_ROGER) {

					Assign_Mission(MISSION_REPAIR);
					return(1);
				}
				break;
		}
		return(TICKS_PER_SECOND*5);
	}
	return(TICKS_PER_SECOND/2);
}


/***********************************************************************************************
 * BuildingClass::Mission_Construction -- Handles mission construction.                        *
 *                                                                                             *
 *    This routine will handle mission construction. When this mission is complete, the        *
 *    building will begin normal operation.                                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before calling this routine        *
 *          again.                                                                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int BuildingClass::Mission_Construction(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Mission_Construction(void)");
#endif
	Validate();
	enum {
		INITIAL,
		DURING
	};
	switch (Status) {
		case INITIAL:
			Begin_Mode(BSTATE_CONSTRUCTION);
			Transmit_Message(RADIO_BUILDING);
			if (IsOwnedByPlayer) {
				Sound_Effect(VOC_CONSTRUCTION, Coord);
			}
			Status = DURING;
			break;

		case DURING:
			if (IsReadyToCommence) {

				/*
				**	When construction is complete, then transmit this
				**	to the construction yard so that it can stop its
				**	construction animation.
				*/
				Transmit_Message(RADIO_COMPLETE);		// "I'm finished."
				Transmit_Message(RADIO_OVER_OUT);		// "You're free."
				Begin_Mode(BSTATE_IDLE);
				Grand_Opening();
				Assign_Mission(MISSION_GUARD);
				PrimaryFacing = Class->StartFace;
			}
			break;
	}
	return(1);
}


/***********************************************************************************************
 * BuildingClass::Mission_Deconstruction -- Handles building deconstruction.                   *
 *                                                                                             *
 *    This state machine is only used when the building is deconstructing as a result of       *
 *    selling.  When this mission is finished, the building will no longer exist.              *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before calling this routine again. *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *   08/13/1995 JLB : Enable selling of units on a repair bay.                                 *
 *   08/20/1995 JLB : Scatters infantry from scattered starting points.                        *
 *=============================================================================================*/
int BuildingClass::Mission_Deconstruction(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Mission_Deconstruction(void)");
#endif
	Validate();
	/*
	**	Always force repair off.
	*/
	Repair(0);

	enum {
		INITIAL,
		HOLDING,
		DURING
	};
	switch (Status) {
		case INITIAL:

			/*
			**	Special check for the repair bay which has the ability to sell
			**	whatever is on it. If there is something on the repair bay, then
			**	it will be sold. If there is nothing on the repair bay, then
			**	the repair bay itself will be sold.
			*/
			if (*this == STRUCT_REPAIR && Transmit_Message(RADIO_NEED_TO_MOVE) == RADIO_ROGER && Distance(Contact_With_Whom()) < 0x0080) {
				TechnoClass * tech = Contact_With_Whom();
				Transmit_Message(RADIO_OVER_OUT);
				tech->Sell_Back(1);
//				House->Refund_Money(tech->Refund_Amount());
//				tech->Limbo();
				Assign_Mission(MISSION_GUARD);
				return(1);
			}

			IsReadyToCommence = false;
			Transmit_Message(RADIO_RUN_AWAY);
			Status = HOLDING;
			break;

		case HOLDING:
			if (!IsTethered) {

				/*
				**	The crew will evacuate from the building. The number of crew
				**	members leaving is equal to the unrecovered cost of the building
				**	divided by 100 (the typical cost of a minigunner infantryman).
				*/
				if (!Special.IsMCVDeploy || *this != STRUCT_CONST) {
					int divisor = 200;
					if (IsCaptured) divisor *= 2;
					int count = (Class->Raw_Cost()+(divisor-1)) / divisor;
					bool engine = false;
					count = Bound(count, 1, 5);

					while (count) {

						/*
						**	Ensure that the player only gets ONE engineer and not from a captured
						**	construction yard.
						*/
						InfantryType typ = Crew_Type();
						while (typ == INFANTRY_E7 && engine) {
							typ = Crew_Type();
						}
						if (typ == INFANTRY_E7) engine = true;
						bool isCiv = typ == INFANTRY_C7 || typ == INFANTRY_C1;

						InfantryClass * infantry = new InfantryClass(typ, House->Class->House);
						if (infantry) {
							// Nyerguds's C&C Patch Project v1.04: Fix "Unable to build more" logic.
							// Spawning crew caused infantry overflow. Refresh sidebar.
							if (TechnoTypeClass::Is_Heap_Full(RTTI_INFANTRY)) {
								Map.Column[Map.Which_Column(RTTI_INFANTRY)].Flag_To_Redraw();
							}
							ScenarioInit++;
							COORDINATE coord = Coord_Add(Center_Coord(), XYP_COORD(0, -12));
							// Nyerguds's C&C Patch Project v1.04: Only spawn infantry from occupied cells.
							if (Map[Coord_Cell(coord)].Cell_Building() != this) {
								// Target coords were corrected to always be on the building.
								coord = Target_Coord();
							}
							COORDINATE infcoord = Map[Coord_Cell(coord)].Closest_Free_Spot(coord, false);
							if (infcoord == 0L) {
								infcoord = coord;
							}
							if (infantry->Unlimbo(infcoord, DIR_N)) {
								if (infantry->Class->IsCivilian) infantry->IsTechnician = true;
								ScenarioInit--;
								infantry->Scatter(0, true);
								ScenarioInit++;
								infantry->Assign_Mission(MISSION_GUARD_AREA);
							} else {
								delete infantry;
							}
							ScenarioInit--;
						}
						count--;
					}
				}

				if (IsOwnedByPlayer) {
					Sound_Effect(VOC_CASHTURN, Coord);
				}

				/*
				**	Destroy all attached objects. ST - 4/24/2020 9:38PM
				*/
				while (Attached_Object()) {
					FootClass * obj = Detach_Object();
					Detach_All(true);
					delete obj;
				}

				Transmit_Message(RADIO_OVER_OUT);
				Status = DURING;
				Begin_Mode(BSTATE_CONSTRUCTION);
				IsReadyToCommence = false;
				IsSurvivorless = true;
				break;
			}
			Transmit_Message(RADIO_RUN_AWAY);
			break;

		case DURING:
			if (IsReadyToCommence) {
				int money = Refund_Amount();

				// Nyerguds's C&C Patch Project v1.04: Fix "Unable to build more" logic.
				// If the building heap is currently in overflow state, the removal will change that.
				bool was_overflow = TechnoTypeClass::Is_Heap_Full(RTTI_BUILDING);

				/*
				**	Construction yards that deconstruct, really just revert back
				**	to an MCV.
				*/
				if (Special.IsMCVDeploy && *this == STRUCT_CONST && House->IsHuman) {
					ScenarioInit++;
					UnitClass * unit = new UnitClass(UNIT_MCV, House->Class->House);
					ScenarioInit--;
					if (unit) {
						// Nyerguds's C&C Patch Project v1.04: Fix "Unable to build more" logic.
						// Check if creating this new unit sets the unit heap in overflow mode.
						if (TechnoTypeClass::Is_Heap_Full(RTTI_UNIT)) {
							Map.Column[Map.Which_Column(RTTI_UNIT)].Flag_To_Redraw();
						}
						// An undeployed construction yard is never a lemon.
						unit->IsALemon = false;

						/*
						**	Unlimbo the MCV onto the map. The MCV should start in the same
						**	health condition that the construction yard was in.
						*/
						int ratio = Health_Ratio();

						Limbo();
						delete this;

						if (unit->Unlimbo(Coord_Snap(Adjacent_Cell(Coord, DIR_SE)), DIR_SW)) {
							unit->Strength = Fixed_To_Cardinal(unit->Class_Of().MaxStrength, ratio);
						} else {

							/*
							**	If, for some strange reason, the MCV could not be placed on the
							**	map, then give the player some money to compensate.
							*/
							House->Refund_Money(money);
						}
					} else {
						House->Refund_Money(money);
						Limbo();

						delete this;
					}

				} else {

					/*
					**	A sold building still counts as a kill, but it just isn't directly
					**	attributed to the enemy. This ensures that triggers fire correctly.
					*/
#ifdef NYERPATCH_OBSOLETE
					WhoLastHurtMe = HOUSE_NONE;
#endif
					Record_The_Kill(NULL, HOUSE_NONE, true);

					/*
					**	The player gets part of the money back for the sell.
					*/
					House->Refund_Money(money);
					Limbo();

					/*
					**	Finally, delete the building from the game.
					*/
					delete this;
				}
				// Nyerguds's C&C Patch Project v1.04: Fix "Unable to build more" logic.
				if (was_overflow) {
					Map.Column[Map.Which_Column(RTTI_BUILDING)].Flag_To_Redraw();
				}
				// Nyerguds's C&C Patch Project v1.04: Recheck placement check on object removal.
				Map.Recheck_Placement();
				House->IsRecalcNeeded = true;
			}
			break;
	}
	return(1);
}


/***********************************************************************************************
 * BuildingClass::Mission_Attack -- Handles attack mission for building.                       *
 *                                                                                             *
 *    Buildings that can attack are processed by this attack mission state machine.            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before calling this routine        *
 *          again.                                                                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int BuildingClass::Mission_Attack(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Mission_Attack(void)");
#endif
	Validate();
	if (*this == STRUCT_SAM) {
		switch (Status) {

			/*
			**	The launcher is underground and awaiting the acquisition of
			**	a target.
			*/
			case SAM_UNDERGROUND:
				IsReadyToCommence = true;
				// Check if target can be cleared. This prevents unnecessary extra popup animations.
				if (Target_Legal(TarCom) && (!Is_Target_Aircraft(TarCom) || As_Aircraft(TarCom)->Altitude == 0 || !In_Range(TarCom, 0))) {
					Assign_Target(TARGET_NONE);
				}
				if (Target_Legal(TarCom)) {
					Set_Rate(2);
					Set_Stage(0);
					// Nyerguds's C&C Patch Project v1.04: SAMs use Ammo to manage their reload.
					Ammo = Class->MaxAmmo;
					Status = SAM_RISING;
					return(1);
				} else {
					Assign_Mission(MISSION_GUARD);
				}
				break;

			/*
			**	The launcher is rising into the ready position so that it
			**	may rotate to face the target.
			*/
			case SAM_RISING:
				if (Fetch_Stage() >= 15) {
					Set_Rate(0);
					PrimaryFacing = DIR_N;
					if (!Target_Legal(TarCom) || !Is_Target_Aircraft(TarCom) || As_Aircraft(TarCom)->Altitude == 0 || !In_Range(TarCom, 0)) {
						// Nyerguds's C&C Patch Project v1.04: SAMs seek new target before popping down.
						Status = SAM_SEEKING;
					} else {
						Status = SAM_READY;
					}
				}
				return(1);

			/*
			**	This is the target tracking state of the launcher. It will rotate
			**	to face the current TarCom of the launcher.
			*/
			case SAM_READY:
				if (Ammo == 0) {
					Assign_Target(TARGET_NONE);
					Status = SAM_LOCKING;
					// Locking for "out of ammo" always gives a 3 second delay.
					return(TICKS_PER_SECOND*3);
				} else if (!Target_Legal(TarCom) || !Is_Target_Aircraft(TarCom) || As_Aircraft(TarCom)->Altitude == 0 || !In_Range(TarCom, 0)) {
					// Nyerguds's C&C Patch Project v1.04: SAMs seek new target before popping down.
					Status = SAM_SEEKING;
				} else {
					if (!PrimaryFacing.Is_Rotating()) {
						DirType facing = Direction(TarCom);
						int diff = ABS(PrimaryFacing.Difference(facing));
						if (diff) {
							PrimaryFacing.Set_Desired(facing);
						}
						// Close enough to try to fire. Same leeway as is given by Can_Fire.
						if (diff <= 8) {
							Status = SAM_FIRING;
						}
					}
				}
				return(1);

			/*
			**	The launcher is in the process of firing.
			*/
			case SAM_FIRING:
				if (Ammo == 0) {
					Assign_Target(TARGET_NONE);
					Status = SAM_LOCKING;
					// Locking for "out of ammo" always gives a 3 second delay.
					return(TICKS_PER_SECOND*3);
				} else if (!Target_Legal(TarCom) || !Is_Target_Aircraft(TarCom) || As_Aircraft(TarCom)->Altitude == 0 || !In_Range(TarCom, 0)) {
					// Nyerguds's C&C Patch Project v1.04: SAMs seek new target before popping down.
					Status = SAM_SEEKING;
				} else {
					FireErrorType error = Can_Fire(TarCom, 0);
					/*
					**	Typical case between shots will be that the error is REARM, which will
					**	keep repeating this code every tick until it becomes FACING, which will
					**	switch it back to status READY, where it will correct its aim and switch
					**	back to this. This loop will continue until the rearm delay is over.
					*/
					switch (error) {
						case FIRE_REARM:
							// Waiting for rearm delay to end. Just pass through and wait longer.
							break;
						case FIRE_OK:
							// Rearm delay passed, target in range. Ready to go.
							Fire_At(TarCom, 0);
							// If no ammo remains, prepare to pop down.
							if (Ammo == 0) {
								Status = SAM_LOCKING;
								// Locking for "out of ammo" always gives a 3 second delay.
								return(TICKS_PER_SECOND*3);
							}
							break;
						case FIRE_FACING:
							// Target moved. Adjust aim.
							Status = SAM_READY;
							break;
						case FIRE_ILLEGAL:
						case FIRE_CANT:
						case FIRE_BLINDED:
						case FIRE_RANGE:
							// Nyerguds's C&C Patch Project v1.04: SAMs seek new target before popping down.
							// Target lost. Find new target.
							Status = SAM_SEEKING;
							break;
					}
				}
				return(1);

// Old version of the logic to make it fire twice. Now it just loops READY and FIRING and checks its Ammo count.
 #ifdef NYERPATCH_OBSOLETE
 			case SAM_READY2:
				if (!Target_Legal(TarCom) || !Is_Target_Aircraft(TarCom) || As_Aircraft(TarCom)->Altitude == 0) {
					Assign_Target(TARGET_NONE);
					Status = SAM_LOCKING;
					return(TICKS_PER_SECOND);
				} else {
					if (!PrimaryFacing.Is_Rotating()) {
						DirType facing = Direction(TarCom);
						if (PrimaryFacing.Difference(facing)) {
							PrimaryFacing.Set_Desired(facing);
						} else {
							Status = SAM_FIRING2;
						}
					}
				}
				return(1);

			case SAM_FIRING2:
				if (!Target_Legal(TarCom) || !Is_Target_Aircraft(TarCom) || As_Aircraft(TarCom)->Altitude == 0) {
					Assign_Target(TARGET_NONE);
					Status = SAM_LOCKING;
				} else {
					FireErrorType error = Can_Fire(TarCom, 0);
					if (error == FIRE_ILLEGAL || error == FIRE_CANT || error == FIRE_RANGE) {
						Assign_Target(TARGET_NONE);
						Status = SAM_LOCKING;
					} else {
						if (error == FIRE_FACING) {
							Status = SAM_READY2;
						} else {
							if (error == FIRE_OK) {
								Fire_At(TarCom, 0);
								Status = SAM_LOCKING;
								return(TICKS_PER_SECOND*3);
							}
						}
					}
				}
				return(1);
#endif

			/*
			**	Rotating to face north in preparation for lowering to reload.
			*/
			case SAM_LOCKING:
				// Check if target can be cleared. This simplifies later checks.
				if (Target_Legal(TarCom) && (!Is_Target_Aircraft(TarCom) || As_Aircraft(TarCom)->Altitude == 0 || !In_Range(TarCom, 0))) {
					Assign_Target(TARGET_NONE);
				}
				if (!PrimaryFacing.Is_Rotating()) {
					// Either at the beginning or end.
					if (PrimaryFacing == DIR_N) {
						if (Ammo == 0) {
							Set_Rate(2);
							Set_Stage(48);
							Status = SAM_LOWERING;
						} else {
							// SAM_WAITING uses Stage as delay counter.
							Set_Rate(1);
							Set_Stage(0);
							Status = SAM_WAITING;
						}
					} else {
						PrimaryFacing.Set_Desired(DIR_N);
					}
				} else if (Ammo > 0 && !Target_Legal(TarCom)) {
					/*
					**	Nyerguds's C&C Patch Project v1.04: SAMs seek new target before popping down.
					**	In the process of rotating back to the north, if it has no current target,
					**	check if there is a possible new target around, and if so, assign it.
					**	This does not switch to SAM_SEEKING to avoid potential endless loops.
					*/
					Assign_Target(Greatest_Threat(THREAT_RANGE));
					if (Target_Legal(TarCom) && Is_Target_Aircraft(TarCom) && As_Aircraft(TarCom)->Altitude > 0 && In_Range(TarCom, 0)) {
						Status = SAM_READY;
						return(1);
					}
				}
				return(1);

			/*
			**	Lowering into the ground in order to reload.
			*/
			case SAM_LOWERING:
				/*
				**	Nyerguds's C&C Patch Project v1.04: Fix extra popup after SAM loses target.
				**	Check if target can be cleared. This prevents unnecessary extra popup animations.
				**	Only do this if it is gone or out of range; if the SAM pops down to reload and comes
				**	back up, you want to prefer shooting at the same target to ensure it gets killed.
				*/
				if (Target_Legal(TarCom) && (!Is_Target_Aircraft(TarCom) || As_Aircraft(TarCom)->Altitude == 0 || !In_Range(TarCom, 0))) {
					Assign_Target(TARGET_NONE);
				}
				if (Fetch_Stage() >= 63) {
					Set_Rate(0);
					Set_Stage(0);
					Status = SAM_UNDERGROUND;
					// Nyerguds's C&C Patch Project v1.04: No SAM reload delay if it didn't fire.
					// Needs a full second to reload. If still fully loaded, there's no delay.
					return(Ammo == Class->MaxAmmo ? 1 : TICKS_PER_SECOND);
				}
				if (Fetch_Rate() == 0) {
					Set_Rate(2);
				}
				/*
				**	Nyerguds's C&C Patch Project v1.04: SAMs seek new target before popping down.
				**	At any point during the lowering, if ammo is still available and a new target
				**	is found, immediately abort and raise again.
				*/
				if (Ammo > 0 && !Target_Legal(TarCom)) {
					Assign_Target(Greatest_Threat(THREAT_RANGE));
					if (Target_Legal(TarCom) && Is_Target_Aircraft(TarCom) && As_Aircraft(TarCom)->Altitude > 0 && In_Range(TarCom, 0)) {
						Status = SAM_RISING;
						Set_Rate(2);
						// set to equivalent popup stage.
						Set_Stage(63 - Fetch_Stage());
						return(1);
					}
				}
				return(1);

			/*
			**	Nyerguds's C&C Patch Project v1.04: SAMs seek new target before popping down.
			**	Ready to lower, taking a moment longer to scan for nearby enemies.
			**	This uses Stage as "countdown" for the wait. Since Draw_It draws
			**	SAM_WAITING as normal (north) facing, this has no visual effect.
			*/
			case SAM_WAITING:
				// If no ammo, or stage count to 2 seconds ended, proceed to lowering.
				if (Ammo == 0 || Fetch_Stage() >= TICKS_PER_SECOND*2) {
					Set_Rate(2);
					Set_Stage(48);
					Status = SAM_LOWERING;
					return(1);
				}
				if (!Target_Legal(TarCom)) {
					// Check if there is a possible new target around, and if so, assign it.
					Assign_Target(Greatest_Threat(THREAT_RANGE));
					if (Target_Legal(TarCom) && Is_Target_Aircraft(TarCom) && As_Aircraft(TarCom)->Altitude > 0 && In_Range(TarCom, 0)) {
						Set_Rate(0);
						Set_Stage(0);
						Status = SAM_READY;
						return(1);
					}
				}
				return(5);

			/*
			**	Nyerguds's C&C Patch Project v1.04: SAMs seek new target before popping down.
			**	Looking for new target
			*/
			case SAM_SEEKING:
				if (Ammo == 0) {
					Assign_Target(TARGET_NONE);
					Status = SAM_LOCKING;
					// Locking for "out of ammo" always gives a 3 second delay.
					return(TICKS_PER_SECOND*3);
				} else {
					Assign_Target(Greatest_Threat(THREAT_RANGE));
					if (Target_Legal(TarCom) && Is_Target_Aircraft(TarCom) && As_Aircraft(TarCom)->Altitude > 0 && In_Range(TarCom, 0)) {
						Status = SAM_READY;
						return(1);
					} else {
						Status = SAM_LOCKING;
						return(TICKS_PER_SECOND);
					}
				}

			default:
				break;
		}

	} else {
		IsReadyToCommence = true;
		switch (Can_Fire(TarCom, 0)) {
			case FIRE_ILLEGAL:
			case FIRE_CANT:
			case FIRE_BLINDED:
			case FIRE_RANGE:
			case FIRE_AMMO:
				Assign_Target(TARGET_NONE);
				Assign_Mission(MISSION_GUARD);
				Commence();
				break;

			case FIRE_FACING:
				PrimaryFacing.Set_Desired(Direction(TarCom));
				return(2);

			case FIRE_REARM:
			case FIRE_BUSY:
				return(1);

			case FIRE_CLOAKED:
				Do_Uncloak();
				break;

			case FIRE_OK:
				Fire_At(TarCom, 0);
				return(1);
		}
	}
	return(TICKS_PER_SECOND);
}


/***********************************************************************************************
 * BuildingClass::Mission_Harvest -- Handles refinery unloading harvesters.                    *
 *                                                                                             *
 *    This state machine handles the refinery when it unloads the harvester.                   *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before calling this routine        *
 *          again.                                                                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int BuildingClass::Mission_Harvest(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Mission_Harvest(void)");
#endif
	Validate();
	enum {
		INITIAL,					// Dock the Tiberium canister.
		WAIT_FOR_DOCK,			// Waiting for docking to complete.
		MIDDLE,					// Offload "bails" of tiberium.
		WAIT_FOR_UNDOCK,		// Waiting for undocking to complete.
		EXITING					// Cause the harvester to drive away.
	};
	switch (Status) {
		case INITIAL:
			Begin_Mode(BSTATE_ACTIVE);
			Status = WAIT_FOR_DOCK;
			break;

		case WAIT_FOR_DOCK:
			if (IsReadyToCommence) {
				IsReadyToCommence = false;
				Status = MIDDLE;
				Begin_Mode(BSTATE_AUX1);
			}
			break;

		case MIDDLE:
			if (IsReadyToCommence) {
				IsReadyToCommence = false;

				/*
				**	Force any bib squaters to scatter.
				*/
				bool old = Special.IsScatter;
				Special.IsScatter = true;
				Map[Adjacent_Cell(Coord_Cell(Center_Coord()), DIR_SW)].Incoming(0, true);
				Special.IsScatter = old;

				FootClass * techno = Attached_Object();
				if (techno) {
					int bail = techno->Offload_Tiberium_Bail();

					if (bail) {
						House->Harvested(bail);
						if (techno->Tiberium_Load()) {
							return(1);
						}
					}
				}
				Begin_Mode(BSTATE_AUX2);
				Status = WAIT_FOR_UNDOCK;
			}
			break;

		case WAIT_FOR_UNDOCK:
			if (IsReadyToCommence) {

				/*
				**	Detach harvester and go back into idle state.
				*/
				Exit_Object(Detach_Object());
				Assign_Mission(MISSION_GUARD);
			}
			break;
	}
	return(1);
}


/***********************************************************************************************
 * BuildingClass::Mission_Repair -- Handles the repair (active) state for building.            *
 *                                                                                             *
 *    This state machine is used when the building is active in some sort of repair or         *
 *    construction mode. The construction yard will animate. The repair facility will repair   *
 *    anything that it docked on it.                                                           *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before calling this routine again. *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *   06/25/1995 JLB : Handles repair facility                                                  *
 *   07/29/1995 JLB : Repair rate is controlled by power rating.                               *
 *=============================================================================================*/
int BuildingClass::Mission_Repair(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Mission_Repair(void)");
#endif
	Validate();
	if (*this == STRUCT_CONST) {
		enum {
			INITIAL,
			DURING
		};
		switch (Status) {
			case INITIAL:
				Begin_Mode(BSTATE_ACTIVE);
				Status = DURING;
				break;

			case DURING:
				if (!In_Radio_Contact()) {
					Assign_Mission(MISSION_GUARD);
				}
				break;
		}
		return(1);
	}

	if (*this == STRUCT_REPAIR) {
		enum {
			INITIAL,
			IDLE,
			DURING
		};
		switch (Status) {
			case INITIAL:
				if (!In_Radio_Contact()) {
					Begin_Mode(BSTATE_IDLE);
					LastRepaired = TARGET_NONE;
					Assign_Mission(MISSION_GUARD);
					return(1);
				}
				IsReadyToCommence = false;
				if (Transmit_Message(RADIO_NEED_TO_MOVE) == RADIO_ROGER && Distance(Contact_With_Whom()) < 0x0010) {
					Status = IDLE;
					return(TICKS_PER_SECOND/4);
				}
				break;

			case IDLE:
				if (!In_Radio_Contact()) {
					LastRepaired = TARGET_NONE;
					Assign_Mission(MISSION_GUARD);
					return(1);
				}

				if (Transmit_Message(RADIO_NEED_TO_MOVE) == RADIO_ROGER) {
					if (Contact_With_Whom()->Health_Ratio() < 0x0100 && Transmit_Message(RADIO_REPAIR) == RADIO_ROGER) {
						TARGET astarget = Contact_With_Whom()->As_Target();
						if (LastRepaired != astarget) {
							LastRepaired = astarget;
							if (IsOwnedByPlayer && !Options.NoRepairAnnounce) {
								Speak(VOX_REPAIRING);
							}
						}
						Status = DURING;
						Begin_Mode(BSTATE_ACTIVE);
						IsReadyToCommence = false;
					} else {
						if (!House->IsHuman) {
							Transmit_Message(RADIO_RUN_AWAY);
						}
					}
//				} else {
//					Assign_Mission(MISSION_GUARD);
//					return(1);
				}
				break;

			case DURING:
				if (!In_Radio_Contact()) {
					Begin_Mode(BSTATE_IDLE);
					Status = IDLE;
					LastRepaired = TARGET_NONE;
					return(1);
				}
				if (IsReadyToCommence && Transmit_Message(RADIO_NEED_TO_MOVE) == RADIO_ROGER) {
					IsReadyToCommence = false;
					long param = Health_Ratio();
					if (Transmit_Message(RADIO_REPAIR, param) != RADIO_ROGER) {
#ifdef OBSOLETE
						if (House->Available_Money() < 10) {
							Transmit_Message(RADIO_RUN_AWAY);
						}
#endif
						Begin_Mode(BSTATE_IDLE);
						Status = IDLE;
#ifdef OBSOLETE
					} else {
						int time = Bound(Fixed_To_Cardinal(TICKS_PER_SECOND, House->Power_Fraction()), 0, TICKS_PER_SECOND);
						time = (TICKS_PER_SECOND + (TICKS_PER_SECOND/2)) - time;
						return(time);
#endif
					}
				}
				break;
		}
		return(TICKS_PER_SECOND/2);
	}

	if (*this == STRUCT_HELIPAD) {
		enum {
			INITIAL,
			DURING
		};
		switch (Status) {
			case INITIAL:
				if (Transmit_Message(RADIO_NEED_TO_MOVE) == RADIO_ROGER && Transmit_Message(RADIO_PREPARED) == RADIO_NEGATIVE) {
					Begin_Mode(BSTATE_ACTIVE);
					Contact_With_Whom()->Assign_Mission(MISSION_SLEEP);
					Status = DURING;
					return(1);
				}
				Assign_Mission(MISSION_GUARD);
				break;

			case DURING:
				if (IsReadyToCommence) {
					if (!In_Radio_Contact() || Transmit_Message(RADIO_NEED_TO_MOVE) == RADIO_NEGATIVE) {
						Assign_Mission(MISSION_GUARD);
						return(1);
					}

					if (Transmit_Message(RADIO_PREPARED) == RADIO_ROGER) {
						Contact_With_Whom()->Assign_Mission(MISSION_GUARD);
						Assign_Mission(MISSION_GUARD);
						return(1);
					}

					if (Transmit_Message(RADIO_RELOAD) != RADIO_ROGER) {
						Assign_Mission(MISSION_GUARD);
						Contact_With_Whom()->Assign_Mission(MISSION_GUARD);
						return(1);
					} else {
						int time = Bound(Fixed_To_Cardinal(TICKS_PER_SECOND, House->Power_Fraction()), 0, TICKS_PER_SECOND);
						time = (TICKS_PER_SECOND*3) - time;
						IsReadyToCommence = false;
						return(time);
					}
				}
				break;
		}
		return(3);
	}
	return(TICKS_PER_SECOND);
}


/***********************************************************************************************
 * BuildingClass::Mission_Missile -- State machine for nuclear missile launch.                 *
 *                                                                                             *
 *    This handles the Temple of Nod launching its nuclear missile.                            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of frames to delay before calling this routine again.      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/04/1995 JLB : Commented.                                                               *
 *=============================================================================================*/
int BuildingClass::Mission_Missile(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Mission_Missile(void)");
#endif
	Validate();
	enum {
		INITIAL,
		DOOR_OPENING,
		LAUNCH_UP,
		LAUNCH_DOWN,
		DONE_LAUNCH
	};

	if (*this == STRUCT_TEMPLE) {
		switch (Status) {

			/*
			** The initial case is responsible for starting the door
			** opening on the building.
			*/
			case INITIAL:
				IsReadyToCommence = false;
				Begin_Mode(BSTATE_ACTIVE);
				Status = DOOR_OPENING;
				return(1);

			/*
			** This polls for the case when the door is actually open and
			** then kicks off the missile smoke.
			*/
			case DOOR_OPENING:
				if (IsReadyToCommence) {
					Begin_Mode(BSTATE_IDLE);
					new AnimClass(ANIM_ATOM_DOOR, Center_Coord());
					Status = LAUNCH_UP;
					return(14);
				}
				return(1);

			/*
			** Once the smoke has been going for a little while this
			** actually handles launching the missile into the air.
			*/
			case LAUNCH_UP:
				{
					BulletClass *bullet = new BulletClass(BULLET_NUKE_UP);
					if (bullet) {
						COORDINATE launch = Coord_Move(Center_Coord(), (DirType)1, 0x1A0);
						bullet->Assign_Target(TARGET_NONE);
						//bullet->Payback = NULL;
						bullet->Strength = 1;
						if (!bullet->Unlimbo(launch, DIR_N)) {
							delete bullet;
							bullet = NULL;
						} else {
							bullet->PrimaryFacing.Set_Current(DIR_N);
							Sound_Effect(VOC_NUKE_FIRE, launch);
							if (House == PlayerPtr) {
								Speak(VOX_NUKE_LAUNCHED);
							}
						}
					}

					if (bullet) {
						Status = LAUNCH_DOWN;
						return(8 * TICKS_PER_SECOND);
					}
				}
				return(1);

			/*
			** Once the missile is in the air, this handles waiting for
			** the missile to be off the screen and then launching one down
			** over the target.
			*/
			case LAUNCH_DOWN:
				{
				 	BulletClass *bullet = new BulletClass(BULLET_NUKE_DOWN);
					if (bullet) {
//						Theme.Queue_Song(THEME_NONE);
						COORDINATE start = Cell_Coord(XY_Cell(Cell_X(House->NukeDest), 1));
						bullet->Assign_Target(::As_Target(House->NukeDest));
						bullet->Set_Payback(this);
						bullet->Strength = 1;
						if (!bullet->Unlimbo(start, DIR_S)) {
							delete bullet;
						} else {
							bullet->PrimaryFacing.Set_Current(DIR_S);
						}
						Speak(VOX_INCOMING_NUKE);
						Sound_Effect(VOC_NUKE_FIRE, start);
					}
					if (bullet) {
						Status = DONE_LAUNCH;
						return(7 * TICKS_PER_SECOND);
					}
				}
				return(1);

			/*
			** Once the missile is done launching this handles allowing
			** the building to sit there with its door open.
			*/
			case DONE_LAUNCH:
				Assign_Mission(MISSION_GUARD);
				return(60);
		}
	}
	return(60);
}


/***********************************************************************************************
 * BuildingClass::Revealed -- Reveals the building to the specified house.                     *
 *                                                                                             *
 *    This routine will reveal the building to the specified house. It will handle updating    *
 *    the sidebar for player owned buildings. A player owned building that hasn't been         *
 *    revealed, is in a state of pseudo-limbo. It cannot be used for any of its special        *
 *    abilities even though it exists on the map for all other purposes.                       *
 *                                                                                             *
 * INPUT:   house -- The house that this building is being revealed to.                        *
 *                                                                                             *
 * OUTPUT:  Was this building revealed by this procedure?                                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool BuildingClass::Revealed(HouseClass * house)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool BuildingClass::Revealed(HouseClass * house)");
#endif
	Validate();
	if (TechnoClass::Revealed(house)) {

		if (!ScenarioInit) {
			House->JustBuilt = Class->Type;
		}
		House->IsRecalcNeeded = true;

		/*
		**	Perform any grand opening here so that in the scenarios where a player
		**	owned house is not yet revealed, it won't be reflected in the sidebar
		**	selection icons.
		*/
		if (!In_Radio_Contact() && (house == House || GameToPlay != GAME_NORMAL) && Mission != MISSION_CONSTRUCTION) {
			Grand_Opening();
		}

		return(true);
	}
	return(false);
}


/***********************************************************************************************
 * BuildingClass::Enter_Idle_Mode -- The building will enter its idle mode.                    *
 *                                                                                             *
 *    This routine is called when the exact mode of the building isn't known. By examining     *
 *    the building's condition, this routine will assign an appropriate mission.               *
 *                                                                                             *
 * INPUT:   initial  -- This this being called during scenario init?                           *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/25/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Enter_Idle_Mode(bool initial)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Enter_Idle_Mode(bool initial)");
#endif
	Validate();
	/*
	**	Assign an appropriate mission for the building. If the ScenarioInit flag is true, then
	**	this must be an initial building. Start such buildings in idle state. For other buildings
	**	it indicates that it is being placed during game play and thus it must start in
	**	the "construction" mission.
	*/
	MissionType mission = MISSION_GUARD;
	if (!initial || ScenarioInit || Debug_Map) {
		Begin_Mode(BSTATE_IDLE);
		mission = MISSION_GUARD;
	} else {
		Begin_Mode(BSTATE_CONSTRUCTION);
		mission = MISSION_CONSTRUCTION;
	}
	Assign_Mission(mission);
}


/***************************************************************************
 * BuildingClass::Update_Specials -- removes computer specials             *
 *                                                                         *
 *                                                                         *
 *                                                                         *
 * INPUT:                                                                  *
 *                                                                         *
 * OUTPUT:                                                                 *
 *                                                                         *
 * WARNINGS:                                                               *
 *                                                                         *
 * HISTORY:                                                                *
 *   06/21/1995 PWG : Created.                                             *
 *=========================================================================*/
void BuildingClass::Update_Specials(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Update_Specials(void)");
#endif
	Validate();
}


/***********************************************************************************************
 * BuildingClass::Pip_Count -- Determines "full" pips to display for building.                 *
 *                                                                                             *
 *    This routine will determine the number of pips that should be filled in when rendering   *
 *    the building.                                                                            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the number of pips to display as filled in.                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/28/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int BuildingClass::Pip_Count(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Pip_Count(void) const");
#endif
	Validate();
	return(Fixed_To_Cardinal(Class->Max_Pips(), House->Tiberium_Fraction()));
}


/***********************************************************************************************
 * BuildingClass::Death_Announcement -- Announce the death of this building.                   *
 *                                                                                             *
 *    This routine is called when the building is destroyed by "unnatural" means. Typically    *
 *    as a result of combat. If the building is known to the player, then it should be         *
 *    announced.                                                                               *
 *                                                                                             *
 * INPUT:   source   -- The object most directly responsible for the building's death.         *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/04/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Death_Announcement(TechnoClass const * ) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Death_Announcement(TechnoClass const * ) const");
#endif
	Validate();
	if (!IsDiscoveredByPlayer && !IsOwnedByPlayer) {
		return;
	}
	if (!Options.IsDeathAnnounce) {
		if (IsOwnedByPlayer) {
			Speak(VOX_STRUCTURE_LOST);
		}
		return;
	}
	bool enemy = !PlayerPtr->Is_Ally(this);
	if (enemy && GameToPlay != GAME_NORMAL) {
		Speak(VOX_ENEMY_STRUCTURE);
	} else {
		switch (House->ActLike) {
			case HOUSE_GOOD:
				Speak(VOX_GDI_STRUCTURE);
				break;

			case HOUSE_BAD:
				Speak(VOX_NOD_STRUCTURE);
				break;

			default:
				if (enemy) {
					Speak(VOX_ENEMY_STRUCTURE);
				}
				break;
		}
	}
}


/***********************************************************************************************
 * BuildingClass::Fire_Direction -- Fetches the direction of firing.                           *
 *                                                                                             *
 *    This routine will return with the default direction to use when firing from this         *
 *    building. This is the facing of the turret except for the case of non-turret equipped    *
 *    buildings that have a weapon (e.g., guard tower).                                        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the default firing direction for this building.                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/04/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
DirType BuildingClass::Fire_Direction(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("DirType BuildingClass::Fire_Direction(void) const");
#endif
	Validate();
	if (Class->IsTurretEquipped) {
		return(PrimaryFacing.Current());
	}
	return(Direction(TarCom));
}


// Nyerguds's C&C Patch Project v1.04: Remap is now handled at type level.
#ifdef NYERPATCH_OBSOLETE
/***********************************************************************************************
 * BuildingClass::Remap_Table -- Fetches the remap table to use for this building.             *
 *                                                                                             *
 *    Use this routine to fetch the remap table to use.  This override function is needed      *
 *    because the default remap table for techno objects presumes the object is a unit.        *
 *    Buildings aren't units.                                                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the proper remap table to use for this building.                      *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/08/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void const * BuildingClass::Remap_Table(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void const * BuildingClass::Remap_Table(void)");
#endif
	Validate();
	return(Class->IsWall ? NULL : House->Remap_Table(IsBlushing, true));
}
#endif

/***********************************************************************************************
 * BuildingClass::Mission_Unload -- Handles the unload mission for a building.                 *
 *                                                                                             *
 *    This is the unload mission for a building. This really only applies to the weapon's      *
 *    factory, since it needs the sophistication of an unload mission due to the door          *
 *    animation.                                                                               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the number of game frames to delay before calling this routine        *
 *          again.                                                                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int BuildingClass::Mission_Unload(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Mission_Unload(void)");
#endif
	Validate();
	if (*this == STRUCT_WEAP) {
		enum {
			INITIAL,
			OPEN,
			LEAVE,
			CLOSE
		};
		UnitClass * unit;
		switch (Status) {
			case INITIAL:
				unit = (UnitClass *)Contact_With_Whom();
				if (unit) {
					unit->Assign_Mission(MISSION_GUARD);
					unit->Commence();
				}
				Open_Door(2, 10);
				Status = OPEN;
				break;

			case OPEN:
				if (Is_Door_Open()) {
					unit = (UnitClass *)Contact_With_Whom();
					if (unit) {
						unit->Assign_Mission(MISSION_MOVE);
						unit->Force_Track(DriveClass::OUT_OF_WEAPON_FACTORY, Adjacent_Cell(Center_Coord(), FACING_SW));
						unit->Set_Speed(128);
						Status = LEAVE;
					} else {
						Close_Door(2, 10);
						Status = CLOSE;
					}
				}
				break;

			case LEAVE:
				if (!IsTethered) {
					Close_Door(2, 10);
					Status = CLOSE;
				}
				break;

			case CLOSE:
				if (Is_Door_Closed()) {
					Enter_Idle_Mode();
				}
				break;
		}
		return(TICKS_PER_SECOND/2);
	}
	Assign_Mission(MISSION_GUARD);
	return(TICKS_PER_SECOND);
}


/***********************************************************************************************
 * BuildingClass::Power_Output -- Fetches the current power output from this building.         *
 *                                                                                             *
 *    This routine will return the current power output for this building. The power output    *
 *    is adjusted according to the damage level of the building.                               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the current power output for this building.                                *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int BuildingClass::Power_Output(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Power_Output(void) const");
#endif
	Validate();
	if (Class->Power) {
		return(Fixed_To_Cardinal(Class->Power, Cardinal_To_Fixed(Class->MaxStrength, LastStrength)));
	}
	return(0);
}


/***********************************************************************************************
 * BuildingClass::Detach -- Handles target removal from the game system.                       *
 *                                                                                             *
 *    This routine is called when the specified target is about to be removed from the game    *
 *    system.                                                                                  *
 *                                                                                             *
 * INPUT:   target   -- The target to be removed from this building's targeting computer.      *
 *                                                                                             *
 *          all      -- Is the target about to be completely eliminated?                       *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Detach(TARGET target, bool all)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Detach(TARGET target, bool all)");
#endif
	Validate();
	TechnoClass::Detach(target, all);
	if (target == WhomToRepay) {
		WhomToRepay = TARGET_NONE;
	}
	if (target == LastRepaired) {
		LastRepaired = TARGET_NONE;
	}
}


/***********************************************************************************************
 * BuildingClass::Refund_Amount -- Fetches the refund amount if building is sold.              *
 *                                                                                             *
 *    This routine will return the amount of money to be refunded to the building's owner      *
 *    if the building is sold.                                                                 *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns with the refund amount available for this building.                        *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/29/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
int BuildingClass::Refund_Amount(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("int BuildingClass::Refund_Amount(void) const");
#endif
	Validate();
	int cost = TechnoClass::Refund_Amount();

	/*
	**	Add in any Tiberium that was stored within the building.
	*/
	if (IsV107 && Class->Capacity > 0) {
		cost += Fixed_To_Cardinal(Class->Capacity, Cardinal_To_Fixed(House->Capacity, House->Tiberium));
	}
	return(cost);
}


/***********************************************************************************************
 * BuildingClass::Crew_Type -- This determines the crew that this object generates.            *
 *                                                                                             *
 *    When selling very cheap buildings (such as the silo), a technician will pop out since    *
 *    generating minigunners would be overkill -- the player could use this loophole to        *
 *    gain an advantage.                                                                       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the infantry type that this building will generate as a survivor.          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/05/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
InfantryType BuildingClass::Crew_Type(void) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("InfantryType BuildingClass::Crew_Type(void) const");
#endif
	Validate();
	switch (Class->Type) {
		case STRUCT_STORAGE:
			if (Random_Pick(0, 1) == 0) {
				return(INFANTRY_C1);
			} else {
				return(INFANTRY_C7);
			}

		case STRUCT_CONST:
			if (!IsCaptured && House->IsHuman && Random_Pick(0, 3) == 0) {
				return(INFANTRY_E7);
			}
			break;

		default:
			break;
	}
	return(TechnoClass::Crew_Type());
}


/***********************************************************************************************
 * BuildingClass::Detach_All -- Possibly abandons production according to factory type.        *
 *                                                                                             *
 *    When this routine is called, it indicates that the building is about to be destroyed     *
 *    or captured. In such a case any production it may be doing, must be abandoned.           *
 *                                                                                             *
 * INPUT:   all   -- Is the object about the be completely destroyed?                          *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/05/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void BuildingClass::Detach_All(bool all)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Detach_All(bool all)");
#endif
	Validate();
	/*
	**	If it is producing something, then it must be abandoned.
	*/
	if (Factory) {
		Factory->Abandon();
		delete Factory;
		Factory = 0;
	}

	/*
	** If the owner HouseClass is building something, and this building can
	** build that thing, we may be the last building for that house that can
	** build that thing; if so, abandon production of it.
	*/
	if (House) {
		int fnum = -1;

		switch (Class->ToBuild) {
			case RTTI_AIRCRAFTTYPE:
				fnum = House->AircraftFactory;
				break;

			case RTTI_INFANTRYTYPE:
				fnum = House->InfantryFactory;
				break;

			case RTTI_UNITTYPE:
				fnum = House->UnitFactory;
				break;

			case RTTI_BUILDINGTYPE:
				fnum = House->BuildingFactory;
				break;

			//case RTTI_SPECIAL:
			//	fnum = House->SpecialFactory;
			//	break;

		}

		/*
		**	Convert the factory number into a real factory pointer.
		*/
		FactoryClass * factory = 0;
		if (fnum != -1) {
			factory = Factories.Raw_Ptr(fnum);
		}

		/*
		**	If a factory was found, then temporarily disable this building and then
		**	determine if any object that is being produced can still be produced. If
		**	not, then the object being produced must be abandoned.
		*/
		if (factory) {
			TechnoClass * object = factory->Get_Object();
			IsInLimbo = true;
			if (object && !object->Techno_Type_Class()->Who_Can_Build_Me(true, false, House->Class->House)) {
				House->Abandon_Production(Class->ToBuild);
			}
			IsInLimbo = false;
		}
	}

	TechnoClass::Detach_All(all);
}


/***********************************************************************************************
 * BuildingClass::Flush_For_Placement -- Handles clearing a zone for object placement.         *
 *                                                                                             *
 *    This routine is used to clear the way for placement of the specified object (usually     *
 *    a building). If there are friendly units blocking the placement area, they are told      *
 *    to scatter. Enemy blocking units are attacked.                                           *
 *                                                                                             *
 * INPUT:   techno     -- Pointer to the object that is desired to be placed.                  *
 *                                                                                             *
 *          cell       -- The cell that placement wants to occur at.                           *
 *                                                                                             *
 *          house      -- The house that is trying to place this.                              *
 *                                                                                             *
 *          placer     -- Building that will react as if attacked if the placement fails.      *
 *                        If this is not specified, this is considered a test only, and        *
 *                        nothing will respond or scatter as a result of this test.            *
 *                                                                                             *
 *          doscatter  -- Always call the function with this set to False.                     *
 *                        To avoid unnecessary scattering, the function calls itself with      *
 *                        this set to True when the area is only blocked by friendlies.        *
 *                                                                                             *
 * OUTPUT:  0 for ok, nothing blocking.                                                        *
 *          1 for occupied by friendlies; tell them to scatter and try again.                  *
 *          2 for occupied by enemies or buildings; try to place somewhere else.               *
 *          3 for occupied by something that is permanently blocking; place somewhere else.    *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/06/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
OccupiedState BuildingClass::Flush_For_Placement(StructType btype, CELL cell, HousesType house, BuildingClass * placer, bool doscatter)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("OccupiedState BuildingClass::Flush_For_Placement(StructType btype, CELL cell, HousesType house, BuildingClass * placer, bool doscatter)");
#endif
	if (btype == STRUCT_NONE || cell <= 0) {
		return(OCCUPIED_BLOCKED);
	}
	BuildingTypeClass const * btc = BuildingTypeClass::As_Pointer(btype);
	OccupiedState blocked = OCCUPIED_FREE;
	COORDINATE center = 0;
	if (placer) {
		// Don't bother calculating the scatter center if this is a test
		// that will never result in actual scattering.
		center = Coord_Add(Cell_Coord(cell), btc->Center);
		SmudgeType bib = SMUDGE_NONE;
		CELL bibcell = cell;
		if (btc->Bib_And_Offset(bib, bibcell)) {
			// A bib is attached: move scatter center half a cell down.
			center += (COORDINATE)0x00800000;
		}
	}
	short const * list = btc->Occupy_List(true);
	while (*list != REFRESH_EOL) {
		CELL newcell = cell + *list++;
		if (!Map.In_Radar(newcell)) {
			blocked = OCCUPIED_BLOCKED;
			continue;
		}
		CellClass * cellobj = &Map[newcell];
		if (!Ground[cellobj->Land_Type()].Build) {
			blocked = OCCUPIED_BLOCKED;
			continue;
		}
		if (cellobj->Overlay != OVERLAY_NONE) {
			// Walls are insurmountable blockers to the AI. Skip immediately.
			OverlayTypeClass const * otc = OverlayTypeClass::As_Pointer(cellobj->Overlay);
			if (otc && !Ground[otc->Land].Build) {
				blocked = OCCUPIED_BLOCKED;
				continue;
			}
		}
		SmudgeType smudge = cellobj->Smudge;
		if ((smudge == SMUDGE_BIB1 || smudge == SMUDGE_BIB2 || smudge == SMUDGE_BIB3) && cellobj->Owner != HOUSE_NONE) {
			// Blocked by a bib. Could trace the origin, check the occupiers / overlappers on the top line,
			// and look what building is blocking it, I guess? Lots of work though. For now just leave it.
			blocked = OCCUPIED_BLOCKED;
			continue;
		}

		// Nyerguds's C&C Patch Project v1.04: Enhanced check for placing AI buildings.
		// Return value was a boolean before; it can now be 3 values.
		// Now loops over all technos so the computer retaliates against all blockers.
		ObjectClass * obj = cellobj->Cell_Techno();
		while (obj) {
			if (!obj->Is_Techno()) {
				continue;
			}
			TechnoClass * occupier = (TechnoClass*)obj;
			RTTIType rtti = occupier->What_Am_I();
			if (occupier->House->Is_Ally(house)) {
				if (rtti == RTTI_BUILDING) {
					// Blocked by allied building; consider this a lost cause.
					blocked = OCCUPIED_BLOCKED;
				} else {
					// Only increase to 1, never decrease if already higher.
					blocked = MAX(blocked, OCCUPIED_FRIENDLY);
					// Only scatter if not in test mode, and when in "doscatter" extra call.
					if (placer && doscatter) {
						occupier->Scatter(center, true);
						// "Incoming" makes enemies scatter too, so don't use it.
						//Map[newcell].Incoming(scatter, true);
					}
				}
			} else {
				blocked = OCCUPIED_HOSTILE;
				// Only act as if attached if not in test mode.
				if (placer) {
					placer->Base_Is_Attacked(occupier);
				}
			}
			obj = obj->Next;
		}
	}
	// Only actually scatter if the building is not truly blocked.
	if (placer && !doscatter && blocked == OCCUPIED_FRIENDLY) {
		return(Flush_For_Placement(btype, cell, house, placer, true));
	}
	return(blocked);
}


void BuildingClass::Hidden(void)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Hidden(void)");
#endif
//	if (IsDiscoveredByPlayer && House->IsHuman) {
//		House->Adjust_Drain(-Class->Drain);
//	}
	TechnoClass::Hidden();
}


CELL BuildingClass::Find_Exit_Cell(TechnoClass const * techno) const
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("CELL BuildingClass::Find_Exit_Cell(TechnoClass const * techno) const");
#endif
	CELL const *ptr;
	CELL origin = Coord_Cell(Coord);
	bool found = false;

	ptr = Class->ExitList;
	if (ptr) {
		while (*ptr != REFRESH_EOL) {
			CELL cell = origin + *ptr++;
			if (Map.In_Radar(cell) && techno->Can_Enter_Cell(cell) == MOVE_OK) {
				return(cell);
			}
		}
	}
	return(0);
}


/***********************************************************************************************
 * BuildingClass::Passes_Proximity_Check -- Determines if building placement is near friendly sq*
 *                                                                                             *
 *    This routine is used by the building placement cursor logic to determine whether the     *
 *    at the current cursor position if the building would be adjacent to another friendly     *
 *    building. In cases where this is not true, then the building cannot be placed at all.    *
 *    This determination is returned by the function.                                          *
 *                                                                                             *
 * INPUT:   homecell -- The cell that the building would like to be placed down at.            *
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
bool BuildingClass::Passes_Proximity_Check(CELL homecell)
{
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("bool BuildingClass::Passes_Proximity_Check(CELL homecell)");
#endif
	/*
	** In editor mode, the proximity check always passes.
	*/
	if (Debug_Map || !House->IsHuman) {
		return(true);
	}

	// Nyerguds's C&C Patch Project v1.04: Allow wall repair-replacement.
	FacingType startf = FACING_N;
	if (Class->IsWall) {
		startf = FACING_NONE;
	}
	/*
	**	Scan through all cells that the building foundation would cover. If any adjacent
	**	cells to these are of friendly persuasion, then consider the proximity check to
	**	have been a success.
	*/
	short const * ptr = Occupy_List(true);
	while (*ptr != REFRESH_EOL) {
		CELL cell = homecell + *ptr++;

		if (!Map.In_Radar(cell)) return(false);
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
			if (Map[newcell].Owner == House->Class->House) {
				return(true);
			}

			// Nyerguds's C&C Patch Project v1.04: Fix helipad adjacency blocked by heli.
			/*
			**	Only check for buildings. Don't mind if they are covered with
			**	a unit (e.g. on helipads)
			*/
			BuildingClass * base = Map[newcell].Cell_Building();
			if (base && base->House->Class->House == House->Class->House) {
				return(true);
			}
		}
	}
	return(false);
}


void BuildingClass::Spawn_Mission_Target(TechnoClass * source, HousesType attacker, bool fromcapture, HousesType oldowner) {
#ifdef INCLUDE_FUNCTION_NAMES
	CCDebugFunc("void BuildingClass::Spawn_Mission_Target(TechnoClass * source, HousesType attacker, bool fromcapture, HousesType oldowner)");
#endif
	// Nyerguds's C&C Patch Project v1.04: Made tech center spawn configurable.

	// Do not spawn the unit if this building was captured before,
	// unless this call comes from the capture handling function.
	if (*this != STRUCT_MISSION || GameToPlay != GAME_NORMAL ||
			(IsCaptured && !fromcapture) || MissionTargetSpawn == INFANTRY_NONE) {
		return;
	}
	HousesType house = MissionTargetHouse;
	// "None" means "spawn as the House of the building". However, if the
	// building was captured, the Person of Interest will try to escape.
	if (house == HOUSE_NONE) {
		house = fromcapture && oldowner != HOUSE_NONE ? oldowner : House->Class->House;
	}

	COORDINATE exitpoint = Center_Coord();
	// Exit point on MISS is configured for this purpose. After all, it has a door.
	if (Class->ExitPoint != 0 && fromcapture) {
		exitpoint = Coord_Add(Coord, Class->ExitPoint);
	}

	InfantryClass * i = new InfantryClass(MissionTargetSpawn, house);
	if (!i) {
		// Creation failed; can't do much. Can't even spring triggers.
		return;
	}

	TriggerClass * trigger = NULL;
	if (MissionTargetTrigger[0] != '\0') {
		trigger = TriggerClass::As_Pointer(MissionTargetTrigger);
	}
	// Apply trigger in advance, so that if Unlimbo fails, it can still be executed.
	if (trigger) {
		i->Trigger = trigger;
		trigger->AttachCount++;
	}

	ScenarioInit++;
	if (i->Unlimbo(exitpoint, fromcapture ? DIR_S : DIR_N)) {
		if (!fromcapture) {
			// If the building blew up, apply damage. If not, the target escapes unscathed.
			int maxstr = i->Class->MaxStrength;
			int minstr = MAX(1, maxstr * 2 / 5);
			i->Strength = Random_Pick(minstr, maxstr);
		}
		i->Look(false);
		ScenarioInit--;
		i->Scatter(Center_Coord(), true);
		ScenarioInit++;
		HouseClass * hobj = HouseClass::As_Pointer(house);
		if (hobj == PlayerPtr) {
			// If player-owned, the new unit announces that it appeared.
			if (MissionTargetSpawn == INFANTRY_RAMBO) {
				Sound_Effect(VOC_RAMBO_ROCK);
			} else if (MissionTargetSpawn == INFANTRY_MOEBIUS) {
				Sound_Effect(VOC_COMMANDER);
			} else {
				// This is a single event, independent from anything else voice
				// related that might be going on. So back up and restore.
				bool wasvoice = AllowVoice;
				AllowVoice = true;
				i->Response_Select();
				AllowVoice = wasvoice;
			}
		}
		i->Assign_Mission(hobj->IsHuman ? MISSION_GUARD : MISSION_GUARD_AREA);
	} else {
		// Ensure that if spawn somehow fails, triggers get executed.
		i->Record_The_Kill(source, attacker);
		delete i;
	}
	ScenarioInit--;
}
