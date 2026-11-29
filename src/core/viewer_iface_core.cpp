
// Terminal UI and dashboard rendering using primitive parameters
//on using primitive arrays for map parsing and verification
#include<iostream>
#include"viewer_iface.h"
#include"level.h"
#include"util.h"
#include"config.h"
#include"state.h"
using namespace std;

void renderDashboard(int playerFloor, int playerRoom,int energy,int time, int score,const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,int emergencyTripsLeft)
{
	printHeader("PLAYER DASHBOARD");
	cout<<"Current Location : F"<<playerFloor<<" - R"<<playerRoom<<endl;
	cout<<"Energy : "<<energy<<"/"<<MAX_ENERGY<<endl;
	cout<<"Time : "<<time<<"/"<<MAX_TIME<<endl;
	cout<<"Score : "<<score<<endl;
	cout<<"Emergency Trips Left : "<<emergencyTripsLeft<<endl;
	cout<<"Inventory items : ";
	if(inventoryCount<0||inventoryCount>MAX_INVENTORY_CAPACITY)
	{
	 cout<<"INVALID ITEMS IN INVENTORY"<<endl;
	 return;}
	 cout<<"("<<inventoryCount<<"/"<<MAX_INVENTORY_CAPACITY<<")"<<endl;
	if(inventoryCount==0)
	cout<<"EMPTY INVENTORY"<<endl;
	else
	{
	for(int i=0;i<inventoryCount;i++)
	{ cout<<"["<<i+1<<"] "<<getEntityName(inventory[i])<<endl;
	}
	}
}
void renderRoomDetails(int floor, int room, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount)
{ printHeader("ROOM DETAILS");
 if(floor<1||floor>NUM_FLOORS||room<1||room>ROOMS_PER_FLOOR)
 { cout<<"Invalid Player location"<<endl;
   return;
}
if(entityCount<0||entityCount>MAX_ENTITIES_PER_ROOM)
{ cout<<"Invalid no of items in Room"<<endl;
return;
}
cout<<"ROOM : F"<<floor<<" - R"<<room<<endl;
 if(entityCount==0)
{
cout<<"No items in the Room"<<endl;
return;
} int pos=1;
for(int i=0; i<entityCount;i++)
{ 
 char sign=roomEntities[floor-1][room-1][i];
 if(sign!=ENT_NONE)
  { 
    cout<<"["<<pos<<"] "<<sign<<" - "<<getEntityName(sign)<<endl;
    pos++;
  }
}
}
void renderAsciiBuilding(int playerFloor, int playerRoom,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1] )
{
	printHeader("Building Map");
	cout<<endl;
	if(playerFloor<1||playerFloor>NUM_FLOORS||playerRoom<1||playerRoom>ROOMS_PER_FLOOR)
	 { cout<<"Player location is invalid.The current position can't be shown."<<endl;  return;
			  }	

	for(int i=NUM_FLOORS;i>=1;i--)
	{ if(i==5||i==4)
		{cout<<"[S3]    ";}
		else if(i==3)
		{cout<<"[S2]    ";}
		else if(i==2)
		{cout<<"[S2/S1] ";}
		else if(i==1)
		 cout<<"[S1]    ";
   else{ cout<<"        ";	
		}
	 cout<<"Floor "<<i<<" ";
	 for(int j=1;j<=ROOMS_PER_FLOOR;j++)
	  {
	  	cout<<"[ F"<<i<<" -R"<<j;
	  	if(i==playerFloor&&j==playerRoom)
	  	{  cout<<" (YOU) ";
		  }
	  	cout<<" ]";
	  	if(j<ROOMS_PER_FLOOR)
	  {  if((i==1||i==2)&&j==2&&horizontalConn[i-1][j-1]==' ')
	    { cout<<"  L1  ";}
		else    
		cout<<"  "<<horizontalConn[i-1][j-1]<<"  ";
	  }
	  }if(i==2 || i==4 || i==5)
	    cout<<"  L2";
		else
		cout<<"    ";
	  cout<<"\n"<<endl;
	}
	cout<<"Vertical connection:"<<endl;
	cout<<"S1:F1-R1----F2-R1"<<endl;
	cout<<"S2:F2-R1----F3-R1"<<endl;
	cout<<"S3:F4-R1----F5-R1"<<endl;
	cout<<"L1:F1-R2/R3---F2-R2/R3"<<endl;
	cout<<"L2:F2-R4---F4-R4---F5-R4"<<endl;
	cout<<"Connection Legend:"<<endl;
	cout<<"D=Door\n#=Wall\nL=Locked Door\nW=Window\nL1/L2=Lift\nS1/S2/S3=Stairs"<<endl;
	cout<<"YOU--Player"<<endl<<endl;
}
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES])
{
	const char* objNames[NUM_OBJECTIVES]={"MASTER KEY COLLECTED","CLUE 4 COLLECTED",
	"CLUE 2 COLLECTED","CLUE 7 COLLECTED","CABINET UNLOCKED","TRAIN KEY COLLECTED",
	"FUSE COLLECTED","FUSE INSTALLED","LIFT PASS COLLECTED","LIFT TWO STARTED","PASSENGER RESCUED",
	"CAT CARRIER COLLECTED","CAT SECURED","TRAIN PREPARED","MISSION WON","MISSION FAIL" };
	printHeader("OBJECTIVES CHECKLIST");
	for(int i=0;i<NUM_OBJECTIVES;i++)
	 { 
	  cout<<"[";
	   if(objectives[i]==1) 
	  { cout<<"o";}
	   else
	  {  cout<<" ";
 } 	  
   cout<<"] "<<objNames[i]<<endl;  
	 }
}

