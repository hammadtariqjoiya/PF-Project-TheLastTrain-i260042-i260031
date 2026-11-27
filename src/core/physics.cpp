#include "physics.h"
#include "switches.h"
#include "util.h"

// Movement validation and resource adjustments without structures
bool isDirectlyConnected(int fromF, int fromR, int toF, int toR,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],char& outConnType)
{
    if (fromF < 0 || fromF >= NUM_FLOORS || toF < 0 || toF >= NUM_FLOORS || fromR < 0 || fromR >= ROOMS_PER_FLOOR || toR < 0 || toR >= ROOMS_PER_FLOOR)
    return false;

    fromF++;fromR++;toF++;toR++;
    if (fromF==toF)
    {
        if (fromR==toR||toR-fromR!=1&&toR-fromR!=-1) return false;
        int gap = (fromR < toR ? fromR : toR) - 1;
        char h = horizontalConn[toF - 1][gap];
        if (h==CONN_NONE||h==CONN_SOLID_WALL) return false;
        outConnType=h;
        return true;
    }
    if (fromR==1&&toR==1) 
    {
        if ((toF - fromF != 1 && toF - fromF != -1) || (fromF == 3 && toF == 4) || (fromF == 4 && toF == 3))
            {
                return false;
            }
        else
            {outConnType=CONN_STAIR;return true;}
    }
    if (((fromF==1&&toF==2)||(fromF==2&&toF==1))&&(fromR==2||fromR==3)&&(toR==2||toR==3)) {outConnType=CONN_LIFT_1;return true;}
    if ((fromF==2||fromF==4||fromF==5)&&(toF==2||toF==4||toF==5)&&(fromR==4&&fromR==toR)) {outConnType=CONN_LIFT_2;return true;}
    return false;
}
bool canTraverse(int targetFloor, int targetRoom, char connType,const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,int emergencyTripsLeft, bool lift2Operational)
{
    if (targetFloor < 0 || targetFloor >= NUM_FLOORS || targetRoom < 0 || targetRoom >= ROOMS_PER_FLOOR)
    return false;
    targetFloor++;targetRoom++;
    if ((connType==CONN_LIFT_2)&&((emergencyTripsLeft)||(lift2Operational))) return true;
    if (connType==CONN_LOCKED_DOOR) if(unlockFloor3Door(inventory, inventoryCount)) return true;
    if (connType==CONN_STAIR||connType==CONN_LIFT_1||connType==CONN_DOOR||connType==CONN_WINDOW ) return true;
    return false;
}
void applyResourceDelta(int& energy, int& time, int deltaEnergy, int deltaTime)
{
    energy+=deltaEnergy;
    energy=clampInt(energy,0,MAX_ENERGY);
    time+=deltaTime;
    time=clampInt(time,0,MAX_TIME);
}
void applyScoreDelta(int& score, int deltaScore)
{
    score+=deltaScore;
}
bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount, char itemSymbol)
{
    for (int i =0;i<inventoryCount;i++)
        if (inventory[i]==itemSymbol) return true;
    return false;
}
bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount, char itemSymbol)
{
    if (inventoryCount>=MAX_INVENTORY_CAPACITY) return false;
    if (hasItem(inventory,inventoryCount,itemSymbol)) return false;
    inventory[inventoryCount] = itemSymbol;
    inventoryCount++;
    return true;
}
bool removeItem(char inventory[], int& inventoryCount, char itemSymbol)
{   
    bool f=false;
    int findex=-1;
    for (int i = 0;i<inventoryCount;i++)
    {
        if (inventory[i]==itemSymbol) {f=true;findex=i;break;}
    }
    if (f)
    {
        for (int i = findex;i<inventoryCount-1;i++) 
        inventory[i]=inventory[i+1];
        inventoryCount--;
        inventory[inventoryCount] = ENT_NONE;
        return true;
    }
    else
        return false;
}
