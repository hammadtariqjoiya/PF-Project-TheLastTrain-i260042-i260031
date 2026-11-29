#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "state.h"
#include "config.h"
#include "util.h"
#include "level.h"
#include <iostream>
using namespace std;
// Modular simulation loop using primitive variables
void runSimulation(int& playerFloor, int& playerRoom,int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    char startBuf[MAX_LINE_LEN];
    char** auditLog = new char*[MAX_AUDIT_LINES];
    for (int i = 0; i < MAX_AUDIT_LINES; i++)
    {
        auditLog[i] = new char[MAX_LINE_LEN];
        auditLog[i][0] = '\0';
    }
    int auditCount = 0;
    while (true)
    {
        cout << "\nEnter Starting Floor: F";
        if (!cin.getline(startBuf, MAX_LINE_LEN)) 
        {
            for (int i = 0; i < MAX_AUDIT_LINES; i++)
            {
                delete[] auditLog[i];
            }
            delete[] auditLog;
            return;
        }
        trimWhitespace(startBuf);
        if (startBuf[0] < '0' || startBuf[0] > '9' || startBuf[1] != '\0')
        {
            cout << "Wrong Player Floor is entered" << endl;
            continue;
        }
        playerFloor = startBuf[0] - '0';

        cout << "Enter Starting Room: R";
        if (!cin.getline(startBuf, MAX_LINE_LEN)) 
        {
            for (int i = 0; i < MAX_AUDIT_LINES; i++)
            {
                delete[] auditLog[i];
            }
            delete[] auditLog;
            return;
        }
        trimWhitespace(startBuf);
        if (startBuf[0] < '0' || startBuf[0] > '9' || startBuf[1] != '\0')
        {
            cout << "Wrong Player Room is entered" << endl;
            continue;
        }
        playerRoom = startBuf[0] - '0';

        if (validateStartingRoom(playerFloor, playerRoom, horizontalConn))
            break;

        cout << "Wrong Player Room is entered" << endl;
    }
    {
        
        renderDashboard(playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,emergencyTripsLeft);
        renderAsciiBuilding(playerFloor,playerRoom,horizontalConn);
        char inputLine[MAX_LINE_LEN];
        while (!checkEndConditions(energy,time,objectives)&&cin.getline(inputLine, MAX_LINE_LEN))
        {
            int i=0,c=0;
            char command[MAX_NAME_LEN];
            trimWhitespace(inputLine);
            if (inputLine[0]=='\0') continue;
            while (inputLine[i]!='\0' && inputLine[i] != ' ' && c<MAX_NAME_LEN-1)
            {
                command[c]=inputLine[i];
                c++;i++;
            }
            command[c]='\0';
            if (inputLine[i]==' ') i++;
            for (int i = 0;i<c;i++)
            {
                command[i]=toupper(command[i]);
            }
            clearScreen();
            if (stringEquals(command, "MOVE"))
            {
                clearScreen();
                while (inputLine[i] == ' ') i++;
                if (inputLine[i]=='\0'||inputLine[i+2]=='\0') {cout << "Wrong Input" << endl; continue;}
                int targetFloor = inputLine[i] - '0';
                if (targetFloor<0||targetFloor>9){cout << "Wrong Input" << endl; continue;}
                else i++;
                if (inputLine[i]!=' ') {cout << "Wrong Input" << endl; continue;}
                while (inputLine[i] == ' ') i++;
                int targetRoom  = inputLine[i] - '0';
                int t_auditFloor=playerFloor,t_auditRoom=playerRoom;
                if (targetRoom<0||targetRoom>9|| inputLine[i + 1] != '\0'){cout << "Wrong Input" << endl; continue;}
                if (targetFloor<1||targetFloor>NUM_FLOORS||targetRoom>ROOMS_PER_FLOOR||targetRoom<1) {cout << "Wrong Input" << endl; continue;}
                if(handleMoveCommand(targetFloor, targetRoom, playerFloor, playerRoom,energy, time, horizontalConn, inventory, inventoryCount,emergencyTripsLeft, objectives[OBJ_LIFT2_ACTIVE]))
                {
                    if (auditCount < MAX_AUDIT_LINES)
                    {
                        sprintf(auditLog[auditCount], "Moved from F%d-R%d to F%d-R%d | Energy-%d Time-%d Score-%d",t_auditFloor,t_auditRoom,targetFloor,targetRoom,energy,time,score);
                        auditCount++;
                    }
                }
            }
            else if (stringEquals(command, "INSPECT"))
            {
                clearScreen();
                if (handleInspectCommand(playerFloor, playerRoom, energy, time,roomEntities, entityCounts[playerFloor - 1][playerRoom - 1],objectives, score))
                {
                    if (auditCount < MAX_AUDIT_LINES)
                    {
                        sprintf(auditLog[auditCount], "Inspected F%d-R%d | Energy-%d Time-%d Score-%d",playerFloor,playerRoom,energy,time,score);
                        auditCount++;
                    }    
                }
            }
            else if (stringEquals(command, "COLLECT"))
            {
                clearScreen();
                while (inputLine[i] == ' ') i++;
                if (inputLine[i] == '\0' || inputLine[i + 1] != '\0') { cout << "Wrong Input" << endl; continue; }
                char item = inputLine[i];
                if(handleCollectCommand(item, playerFloor, playerRoom, energy, time, score,roomEntities, entityCounts[playerFloor - 1][playerRoom - 1],inventory, inventoryCount, objectives))
                {
                    if (item==ENT_EMERGENCY_CARD) emergencyTripsLeft=3;
                    if (auditCount < MAX_AUDIT_LINES)
                    {
                        sprintf(auditLog[auditCount], "Collected %s | Energy-%d Time-%d Score-%d",getEntityName(item),energy,time,score);
                        auditCount++;
                    }
                }
            }
            else if (stringEquals(command, "USE"))
            {
                clearScreen();
                while (inputLine[i] == ' ') i++;
                if (inputLine[i] == '\0' || inputLine[i + 1] != '\0') { cout << "Wrong Input" << endl; continue; }
                char item = inputLine[i];
                if(handleUseCommand(item, playerFloor, playerRoom, energy, time, score,inventory, inventoryCount, objectives))
                if (auditCount < MAX_AUDIT_LINES)
                {
                    sprintf(auditLog[auditCount], "Used %s | Energy-%d Time-%d Score-%d",getEntityName(item),energy,time,score);
                    auditCount++;
                }
            }
            else if (stringEquals(command, "UNLOCK"))
            {
                clearScreen();
                while (inputLine[i]==' ') i++;
                const char* code = inputLine + i;
                if (handleUnlockCabinetCommand(code, playerFloor, playerRoom, objectives, score,roomEntities, entityCounts[playerFloor - 1][playerRoom - 1]))
                {
                    applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                    if (auditCount < MAX_AUDIT_LINES)
                        {
                            sprintf(auditLog[auditCount], "Unlocked Cabinet | Energy-%d Time-%d Score-%d",energy,time,score);
                            auditCount++;
                        }
                }
            }
            else if (stringEquals(command, "HELP"))
            {
                clearScreen();
                cout << "HELP: \nAllowed Actions: \nMOVE <floor> <room> \nINSPECT \nCOLLECT <itemSymbol> \nUSE <itemSymbol> \nUNLOCK <CabinetCode> \nMAP \nSTATUS \nSAVE \nLOAD \nROOM \nOBJECTIVES \nQUIT " << endl;
                cout << "SYMBOLS: " << endl 
                << ENT_MASTER_KEY << "=" << getEntityName(ENT_MASTER_KEY) << ", "<< endl 
                << ENT_FUSE << "=" << getEntityName(ENT_FUSE) << ", "<< endl 
                << ENT_LIFT_PASS << "=" << getEntityName(ENT_LIFT_PASS) << ", "<< endl 
                << ENT_CAT_CARRIER << "=" << getEntityName(ENT_CAT_CARRIER) << ", "<< endl 
                << ENT_MEDICAL_KIT << "=" << getEntityName(ENT_MEDICAL_KIT) << ", "<< endl 
                << ENT_EMERGENCY_CARD << "=" << getEntityName(ENT_EMERGENCY_CARD) << ", "<< endl 
                << ENT_CABINET_TRAIN_KEY << "=" << getEntityName(ENT_CABINET_TRAIN_KEY) << ", "<< endl 
                << ENT_ENERGY_PACK << "=" << getEntityName(ENT_ENERGY_PACK) << ", "<< endl 
                << ENT_EMERGENCY_TOOLKIT << "=" << getEntityName(ENT_EMERGENCY_TOOLKIT) << ", "<< endl 
                << ENT_OBSERVATION_TOKEN << "=" << getEntityName(ENT_OBSERVATION_TOKEN) << endl;
                if (auditCount < MAX_AUDIT_LINES)
                {
                    sprintf(auditLog[auditCount], "Displayed HELP | Energy-%d Time-%d Score-%d",energy,time,score);
                    auditCount++;
                }
                continue;
            }
            else if (stringEquals(command, "QUIT"))
            {
                objectives[OBJ_MISSION_FAILED] = true;
                if (auditCount < MAX_AUDIT_LINES)
                {
                    sprintf(auditLog[auditCount], "Game Exited without completion | Energy-%d Time-%d Score-%d",energy,time,score);
                    auditCount++;
                }
                break;
            }
            else if (stringEquals(command, "STATUS")||stringEquals(command, "INVENTORY"))
            {
                clearScreen();
                renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
                if (auditCount < MAX_AUDIT_LINES)
                {
                    sprintf(auditLog[auditCount], "Showed Inventory | Energy-%d Time-%d Score-%d",energy,time,score);
                    auditCount++;
                }
                continue;
            }
            else if (stringEquals(command, "MAP"))
            {
                clearScreen();
                renderAsciiBuilding(playerFloor,playerRoom,horizontalConn);
                if (auditCount < MAX_AUDIT_LINES)
                {
                    sprintf(auditLog[auditCount], "Displayed Map | Energy-%d Time-%d Score-%d",energy,time,score);
                    auditCount++;
                }
                continue;
            }
            else if (stringEquals(command, "SAVE"))
            {
                if(saveGameStateToFile("out/savegame.txt",playerFloor, playerRoom,energy, time, score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,entityCounts)) cout << "Game Saved!" << endl;
                if (auditCount < MAX_AUDIT_LINES)
                {
                    sprintf(auditLog[auditCount], "Saved Game | Energy-%d Time-%d Score-%d",energy,time,score);
                    auditCount++;
                }
                continue;
            }
            else if (stringEquals(command, "LOAD"))
            {
                if (loadGameStateFromFile("out/savegame.txt",playerFloor,playerRoom, energy,time,score,inventory, inventoryCount,objectives, emergencyTripsLeft,roomEntities,entityCounts)) cout << "Game loaded Successfully!" << endl;
                else cout << "File could not be loaded!" << endl;
                if (auditCount < MAX_AUDIT_LINES)
                {
                    sprintf(auditLog[auditCount], "Loaded Game | Energy-%d Time-%d Score-%d",energy,time,score);
                    auditCount++;
                }
            }
            else if (stringEquals(command, "ROOM"))
            {
                clearScreen();
                renderRoomDetails(playerFloor, playerRoom, roomEntities, entityCounts[playerFloor-1][playerRoom-1]);
                if (auditCount < MAX_AUDIT_LINES)
                {
                    sprintf(auditLog[auditCount], "Displayed Room Details | Energy-%d Time-%d Score-%d",energy,time,score);
                    auditCount++;
                }
            }
            else if (stringEquals(command, "OBJECTIVES"))
            {
                clearScreen();
                renderObjectivesChecklist(objectives);
                if (auditCount < MAX_AUDIT_LINES)
                {
                    sprintf(auditLog[auditCount], "Displayed Objectives | Energy-%d Time-%d Score-%d",energy,time,score);
                    auditCount++;
                }
            }
            else 
            { 
                cout << "Unknown command. Type HELP to visit Game Manual." << endl;
                continue; 
            }
            if (playerFloor==5&&playerRoom==2&&objectives[OBJ_CAT_SECURED]&&objectives[OBJ_PASSENGER_RESCUED]&&objectives[OBJ_TRAIN_PREPARED])
            {
                objectives[OBJ_MISSION_WON] = true;
                applyScoreDelta(score,SCORE_MISSION_VICTORY);
                if (auditCount < MAX_AUDIT_LINES)
                {
                    sprintf(auditLog[auditCount], "MISSION WON Energy-%d Time-%d Score-%d",energy,time,score);
                    auditCount++;
                }
            }
            renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
        }
    }
    if (!objectives[OBJ_MISSION_WON]) objectives[OBJ_MISSION_FAILED]=true;
    
    renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
    renderObjectivesChecklist(objectives);
    writeGameSummaryReport("./out/game_summary.txt",score,energy,time,objectives,objectives[OBJ_MISSION_WON],auditLog,auditCount); 
    for (int i = 0; i < MAX_AUDIT_LINES; i++)
    {
        delete[] auditLog[i];
    }
    delete[] auditLog;
    return;

}
bool handleMoveCommand(int targetFloor, int targetRoom,int& currentFloor, int& currentRoom,int& energy, int& time,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,int& emergencyTripsLeft, bool lift2Operational)
{
    char ctype;
    if (!isDirectlyConnected(currentFloor, currentRoom, targetFloor, targetRoom, horizontalConn, ctype)) {cout << "THE ROOMS ARE NOT DIRECTLY CONNECTED!." << endl;return false;}
    if (!canTraverse(targetFloor, targetRoom, ctype, inventory, inventoryCount, emergencyTripsLeft, lift2Operational)) {cout << "YOU CANNOT TRAVERSE THESE ROOMS!" << endl;return false;}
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
    return true;
}
bool handleInspectCommand(int currentFloor, int currentRoom,int& energy, int& time,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount,bool objectives[NUM_OBJECTIVES], int& score)
{
    if (entityCount==0) cout << "THE ROOM IS EMPTY!" << endl;
    else 
    {
        for (int i=0;i<entityCount;i++)
        {
            char sym=roomEntities[currentFloor-1][currentRoom-1][i];
            cout << getEntityName(sym) << "( \'" << sym << "\' )" << endl;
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
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,int& energy, int& time, int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES])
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
    if (!rs){ cout << "item not found" << endl;return false;}
    switch (itemSymbol)
    {
        case ENT_NONE:
        case ENT_CAT:
        case ENT_PASSENGER:
        case ENT_CLUE_4:
        case ENT_CLUE_2:
        case ENT_CLUE_7:
        case  ENT_CONTROL_PANEL:
            cout << "ITEM CANNOT BE COLLECTED!" << endl;
            return false;
    }
    if (itemSymbol==ENT_CABINET_TRAIN_KEY&&(!objectives[OBJ_CABINET_UNLOCKED])) {cout << "Train key is not yielded yet, unlock cabinet to unlock the TRAIN key." << endl; return false;}                           
    if (bs) if(!addItem(inventory, inventoryCount, itemSymbol)) {cout << "The item can't be collected as the bag is full" << endl; return false;}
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
    }
    return removeItem(roomEntities[currentFloor-1][currentRoom-1],entityCount,itemSymbol);   
}
bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,int& energy, int& time, int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES])
{
if (!hasItem(inventory,inventoryCount,itemSymbol)) {cout << "the item could not be found in the inventory" << endl;return false;}
switch(itemSymbol)
{
    case ENT_FUSE:
        if (currentFloor!=3||currentRoom!=4) {cout << "Incorrect floor or room, the item is not allowed to be used here!"<< endl;return false;}
        if (!objectives[OBJ_FUSE_COLLECTED]) {cout << "Since fuse is not collected yet,so it can't be used!"  << endl;return false;}
        if (objectives[OBJ_FUSE_INSTALLED]) {cout << "Fuse was already installed!"<< endl;return false;}
        if(!(installFuseControlPanel(inventory,inventoryCount,objectives,score))) {cout << "fuse could not be used" << endl;return false;}
        if (objectives[OBJ_LIFT_PASS]) objectives[OBJ_LIFT2_ACTIVE]  = true;
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        return true;
    case ENT_MEDICAL_KIT:
        if (currentFloor!=4||currentRoom!=1) {cout << "Incorrect floor or room, the item is not allowed to be used here!"<< endl;return false;}
        if (objectives[OBJ_PASSENGER_RESCUED]) {cout << "Passenger was already rescued!"<< endl;return false;}
        objectives[OBJ_PASSENGER_RESCUED]=true;
        applyScoreDelta(score,SCORE_RESCUE_PASSENGER);
        break;
    case ENT_CAT_CARRIER:
        if (currentFloor!=3||currentRoom!=3) {cout << "Incorrect floor or room, the item is not allowed to be used here!"<< endl;return false;}
        if (!objectives[OBJ_CAT_CARRIER]) {cout << "cat carrier has not yet been collected so can't be used!"<< endl;return false;}
        if (objectives[OBJ_CAT_SECURED]) {cout << "the cat was already secured!"<< endl;return false;}
        objectives[OBJ_CAT_SECURED]=true;
        applyScoreDelta(score,SCORE_SECURE_CAT);
        break;
    case ENT_CABINET_TRAIN_KEY:
        if (currentFloor!=5||currentRoom!=2) {cout << "Incorrect floor or room, the item is not allowed to be used here!"<< endl;return false;}
        if (!(objectives[OBJ_CABINET_UNLOCKED]&&objectives[OBJ_PASSENGER_RESCUED]&&objectives[OBJ_CAT_SECURED])) {cout << "Train can't be yet prepared as one or more pre requesites (unlocking cabinet, rescuing passenger, securing cat) are not yet been completed."<< endl;return false;}
        if (objectives[OBJ_TRAIN_PREPARED]) {cout << "The train was already prepared!"<< endl;return false;}
        objectives[OBJ_TRAIN_PREPARED]=true;
        applyScoreDelta(score,SCORE_PREPARE_TRAIN);
        break;
    default:
        {cout << "This item can't be used" << endl; return false;}
}
if (!removeItem(inventory,inventoryCount,itemSymbol)) {cout << "the item could not be used." << endl; return false;}
applyResourceDelta(energy,time,COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
return true;
}
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,bool objectives[NUM_OBJECTIVES], int& score,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int& entityCount)
{
    if (currentFloor!=5||currentRoom!=1) {cout << "The cabinet cannot be unlocked here!" << endl;return false;}
    if (objectives[OBJ_CABINET_UNLOCKED]) {cout << "The cabinet is already unloCked!"<< endl;return false;}
    if (!hasItem(roomEntities[currentFloor-1][currentRoom-1],entityCount,ENT_CABINET_TRAIN_KEY)) {cout << "The cabinet does not contain the train key!"<< endl;return false;}
    if (!(objectives[OBJ_CLUE_4]&&objectives[OBJ_CLUE_2]&&objectives[OBJ_CLUE_7])) {cout << "This action will only be allowed after getting all the clue digits!"<< endl;return false;}
    if (!verifyCabinetCode(code,objectives)) {cout << "Incorrect code entered!"<< endl;return false;}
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
