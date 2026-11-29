#include "switches.h"
#include "physics.h"
#include <cstring>
#include"state.h"
#include"config.h"

// Door lock mechanics, lifts, and cabinet verification without structures
bool canUseLift1(int fromFloor, int toFloor)
{
    if ((fromFloor==1&&toFloor==2)||(fromFloor==2&&toFloor==1)) return true;
    return false; 
}
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft)
{
    if ((fromFloor!=toFloor)&&(fromFloor==2||fromFloor==4||fromFloor==5)&&(toFloor==2||toFloor==4||toFloor==5))
        if (lift2Operational||(emergencyTripsLeft>0))
        return true;
    return false;
}
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount)
{
    for (int i = 0;i<inventoryCount;i++)
    {
        if (inventory[i]==ENT_MASTER_KEY) return true;
    }
    return false;
}
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,bool objectives[NUM_OBJECTIVES], int& score)
{
    bool f=false;
    int findex=-1;
    for (int i = 0;i<inventoryCount;i++)
    {
        if (inventory[i]==ENT_FUSE) {f=true;findex=i;}
    }
    if (f)
    {
        objectives[OBJ_FUSE_INSTALLED]=true;
        for (int i = findex;i<inventoryCount-1;i++) inventory[i]=inventory[i+1];
        inventoryCount--;
        applyScoreDelta(score,SCORE_INSTALL_FUSE);
        return true;
    }
    else
        return false;
}
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES])
{
    if (strlen(enteredCode)!=3) return false;
    if (objectives[OBJ_CLUE_4]&&objectives[OBJ_CLUE_2]&&objectives[OBJ_CLUE_7])
    if ((enteredCode[0]==ENT_CLUE_4)&&(enteredCode[1]==ENT_CLUE_2)&&(enteredCode[2]==ENT_CLUE_7)) return true;
    return false;
}
