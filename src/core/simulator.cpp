#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include "level.h"
#include <iostream>
using namespace std;
// Modular simulation loop using primitive variables
void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]);

bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational)
                       {
                            char ctype;
                            if (!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, ctype)) {return false;}
                            if (!canTraverse(targetFloor, targetRoom, ctype, inventory, inventoryCount, emergencyTripsLeft, lift2Operational)) {return false;}
                            switch (ctype)
                            { 
                                case CONN_LIFT_1:applyResourceDelta(energy, time, COST_MOVE_LIFT_ENERGY, COST_MOVE_LIFT_TIME);break;
                                case CONN_LIFT_2:applyResourceDelta(energy, time, COST_MOVE_LIFT_ENERGY, COST_MOVE_LIFT_TIME); if (!lift2Operational) emergencyTripsLeft--; break;
                                case CONN_STAIR:applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);break;
                                case CONN_LOCKED_DOOR:applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);break;
                                case CONN_DOOR:applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);break;
                                case CONN_WINDOW :applyResourceDelta(energy, time, COST_MOVE_WINDOW_ENERGY, COST_MOVE_WINDOW_TIME);break;
                            }
                            currentFloor=targetFloor;
                            currentRoom=targetRoom;
                            clampInt(energy,0,MAX_ENERGY);
                            clampInt(time,0,MAX_TIME);
                            return true;
                       }

bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score)
                          {
                            if (entityCount==0) cout << "The room is empty" << endl;
                            else 
                            {
                                for (int i=0;i<entityCount;i++)
                                {
                                        char sym=roomEntities[currentFloor-1][currentRoom-1][i];
                                        cout << getEntityName(sym) << endl;
                                        switch (sym)
                                        {
                                            case ENT_CLUE_4:
                                                if (!objectives[OBJ_CLUE_4])
                                                {
                                                    applyScoreDelta(score, SCORE_CLUE_FOUND);
                                                    objectives[OBJ_CLUE_4]=true;
                                                } 
                                                break;
                                            case ENT_CLUE_2:
                                                if (!objectives[OBJ_CLUE_2])
                                                {
                                                    applyScoreDelta(score, SCORE_CLUE_FOUND);
                                                    objectives[OBJ_CLUE_2]=true;
                                                } 
                                                break;
                                            case ENT_CLUE_7:
                                                if (!objectives[OBJ_CLUE_7])
                                                {
                                                    applyScoreDelta(score, SCORE_CLUE_FOUND);
                                                    objectives[OBJ_CLUE_7]=true;
                                                } 
                                                break;
                                        }
                                }
                            }                                                        
                            applyResourceDelta(energy,time,COST_INSPECT_ENERGY,COST_INSPECT_TIME);
                            return true;
                          }

bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES])
                          {
                            bool rs=false,bs = !(itemSymbol == ENT_EMERGENCY_TOOLKIT || itemSymbol == ENT_ENERGY_PACK || itemSymbol == ENT_OBSERVATION_TOKEN);
                            for (int i =0;i<entityCount;i++)
                            {
                                char sym = roomEntities[currentFloor-1][currentRoom-1][i];
                                if (sym==itemSymbol)
                                {
                                    rs = true;             
                                    break;
                                }
                            }                   
                            if (!rs) return false;
                            switch (itemSymbol)
                            {
                                case ENT_NONE:
                                case ENT_CAT:
                                case ENT_PASSENGER:
                                case ENT_CLUE_4:
                                case ENT_CLUE_2:
                                case ENT_CLUE_7:
                                case  ENT_CONTROL_PANEL:
                                    return false;
                            }
                            if (itemSymbol==ENT_CABINET_TRAIN_KEY&&(!objectives[OBJ_CABINET_UNLOCKED])) return false;                           
                            if (bs) if(!addItem(inventory, inventoryCount, itemSymbol)) return false;
                            applyResourceDelta(energy,time,COST_ITEM_PICKUP_ENERGY,COST_ITEM_PICKUP_TIME); 
                            switch (itemSymbol)
                            {
                                case ENT_EMERGENCY_TOOLKIT:
                                    applyResourceDelta(energy,time,BONUS_EMERGENCY_TOOLKIT,0);
                                    break;
                                case ENT_ENERGY_PACK:
                                    applyResourceDelta(energy,time,BONUS_ENERGY_PACK,0);
                                    break;
                                case ENT_OBSERVATION_TOKEN:
                                    applyResourceDelta(energy,time,0,BONUS_OBSERVATION_TOKEN);
                                    break;
                                case ENT_MASTER_KEY:
                                    objectives[OBJ_MASTER_KEY]=true;
                                    applyScoreDelta(score,SCORE_KEY_COLLECT);
                                    break;
                                case ENT_CABINET_TRAIN_KEY:
                                    applyScoreDelta(score,SCORE_TRAIN_KEY);
                                    objectives[OBJ_TRAIN_KEY]=true;
                                    break;
                                case ENT_FUSE:
                                    objectives[OBJ_FUSE_COLLECTED]=true;
                                    break;
                                case ENT_CAT_CARRIER:
                                    objectives[OBJ_CAT_CARRIER]=true;
                                    break;
                                case ENT_LIFT_PASS:
                                    if ((objectives[OBJ_FUSE_INSTALLED])) {objectives[OBJ_LIFT2_ACTIVE]=true;}
                                    applyScoreDelta(score,SCORE_LIFT_PASS);
                                    objectives[OBJ_LIFT_PASS]=true;
                                    break;
                                default:
                                    break;
                                case ENT_NONE:
                                case ENT_CAT:
                                case ENT_PASSENGER:
                                case ENT_CLUE_4:
                                case ENT_CLUE_2:
                                case ENT_CLUE_7:
                                case  ENT_CONTROL_PANEL:
                                    return false;
                            }
                            return removeItem(roomEntities[currentFloor-1][currentRoom-1],entityCount,itemSymbol);   
                          }

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES])

                      {
                        if (!hasItem(inventory,inventoryCount,itemSymbol)) return false;
                        switch(itemSymbol)
                        {
                            case ENT_FUSE:
                                if (currentFloor!=3||currentRoom!=4) return false;
                                if (!objectives[OBJ_FUSE_COLLECTED]) return false;
                                if (objectives[OBJ_FUSE_INSTALLED]) return false;
                                objectives[OBJ_FUSE_INSTALLED]=true;
                                if (objectives[OBJ_LIFT_PASS]) objectives[OBJ_LIFT2_ACTIVE]  = true;
                                applyScoreDelta(score,SCORE_INSTALL_FUSE);
                                break;
                            case ENT_MEDICAL_KIT:
                                if (currentFloor!=4||currentRoom!=1) return false;
                                if (objectives[OBJ_PASSENGER_RESCUED]) return false;
                                objectives[OBJ_PASSENGER_RESCUED]=true;
                                applyScoreDelta(score,SCORE_RESCUE_PASSENGER);
                                break;
                            case ENT_CAT_CARRIER:
                                if (currentFloor!=3||currentRoom!=3) return false;
                                if (!objectives[OBJ_CAT_CARRIER]) return false;
                                if (objectives[OBJ_CAT_SECURED]) return false;
                                objectives[OBJ_CAT_SECURED]=true;
                                applyScoreDelta(score,SCORE_SECURE_CAT);
                                break;
                            case ENT_CABINET_TRAIN_KEY:
                                if (currentFloor!=5||currentRoom!=2) return false;
                                if (!objectives[OBJ_CABINET_UNLOCKED]) return false;
                                if (objectives[OBJ_TRAIN_PREPARED]) return false;
                                objectives[OBJ_TRAIN_PREPARED]=true;
                                applyScoreDelta(score,SCORE_PREPARE_TRAIN);
                                break;
                            default:
                                return false;
                        }
                        if (!removeItem(inventory,inventoryCount,itemSymbol)) return false;
                        applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                        return true;
                      }

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount)
                                {
                                    if (currentFloor!=5||currentRoom!=1) return false;
                                    if (objectives[OBJ_CABINET_UNLOCKED]) return false;
                                    if (!hasItem(roomEntities[currentFloor-1][currentRoom-1],entityCount,ENT_CABINET_TRAIN_KEY)) return false;
                                    if (!(objectives[OBJ_CLUE_4]&&objectives[OBJ_CLUE_2]&&objectives[OBJ_CLUE_7])) return false;
                                    if (!stringEquals(code,"427")) return false;
                                    objectives[OBJ_CABINET_UNLOCKED]=true;
                                    applyScoreDelta(score,SCORE_CABINET_UNLOCK); 
                                    return true;
                                }

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES])
{
    if ((energy<=0) || (time<=0)) return true;
    if (objectives[OBJ_MISSION_WON]) return true;
    if (objectives[OBJ_MISSION_FAILED]) return true;
    return false;
}
