
// File persistence for savegame.txt and game_summary.txt using primitive variables
#include"logger.h"
#include"state.h"
#include"config.h"
#include"util.h"
#include<fstream>
#include<iostream>
using namespace std;
bool saveGameStateToFile(const char* filename, int playerFloor,int playerRoom,int energy,int time,int score, const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,const bool objectives[NUM_OBJECTIVES],int emergencyTripsLeft, const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] )
	{
		if(filename==nullptr)
		{return false;
		}
		if(playerFloor<1||playerFloor>NUM_FLOORS||playerRoom<1||playerRoom>ROOMS_PER_FLOOR
		||energy<0||energy>MAX_ENERGY||time<0||time>MAX_TIME||inventoryCount<0||inventoryCount>MAX_INVENTORY_CAPACITY
		||emergencyTripsLeft<0||emergencyTripsLeft>3)
		return false;
		for(int i=0;i<NUM_FLOORS;i++)
		{for(int j=0;j<ROOMS_PER_FLOOR;j++)
		 {if(entityCounts[i][j]<0||entityCounts[i][j]>MAX_ENTITIES_PER_ROOM)
		          return false;	
	     }
		}
		ofstream write(filename);
		if(!write)
		{return false;
		}
		write<<"LAST_TRAIN_SAVED"<<endl;
		write<<playerFloor<<" "<<playerRoom<<" "<<energy<<" "<<time<<" "<<score<<" "<<inventoryCount<<endl;
		for(int i=0;i<MAX_INVENTORY_CAPACITY;i++)
		{
			write<<(i<inventoryCount?(int)inventory[i]:ENT_NONE)<<" ";
		}
		write<<endl;
		write<<emergencyTripsLeft<<endl;
		for(int i=0;i<NUM_OBJECTIVES;i++)
		{
			write<<objectives[i]<<" ";
		}
		write<<endl;
  for(int i=0;i<NUM_FLOORS;i++)
	{ for(int j=0;j<ROOMS_PER_FLOOR;j++)
		{ write<<entityCounts[i][j]<<" ";
		for(int k=0;k<MAX_ENTITIES_PER_ROOM;k++)
		  { 
		   write<<(k<entityCounts[i][j]?(int)roomEntities[i][j][k]:ENT_NONE) << " ";
		  }write<<endl;
        }
	}
	write.close();
	if(!write)
{
    return false;
}

	return true;
	}
bool loadGameStateFromFile(const char* filename, int& playerFloor,int& playerRoom,int&energy,int& time,int& score,char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES],int& emergencyTripsLeft, char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] )
{
	if(filename==nullptr)
	{ 
	return false;
	}
	ifstream load(filename);
	if(!load)
	{ return false;
	}
	char line[MAX_LINE_LEN];
	if(!load.getline(line,MAX_LINE_LEN))
	return false;
	trimWhitespace(line);
	if(!stringEquals(line,"LAST_TRAIN_SAVED"))
	return false;
	int t_playerFloor ,t_playerRoom,t_energy,t_time,t_score;
	int t_inventory[MAX_INVENTORY_CAPACITY];
	int t_inventoryCount;
	int t_objectives[NUM_OBJECTIVES];
	int t_emergencyTripsLeft;
	 int t_roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
	 int t_entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR];
	 load>>t_playerFloor>>t_playerRoom>>t_energy>>t_time>>t_score>>t_inventoryCount;
	 for( int i=0;i<MAX_INVENTORY_CAPACITY;i++)
	 {
	 	 load>>t_inventory[i];
	 }
	load>>t_emergencyTripsLeft;
   for(int i=0;i<NUM_OBJECTIVES;i++)
   {
   	load>>t_objectives[i];
   }
   for(int i=0;i<NUM_FLOORS;i++)
   {
   	for(int j=0;j<ROOMS_PER_FLOOR;j++)
   	{ load>>t_entityCounts[i][j];
   	  for(int k=0; k<MAX_ENTITIES_PER_ROOM;k++)
   	  {load>>t_roomEntities[i][j][k];
		 }
	   }
   }
	if(!load)
	{ return false;
	}
	{char extra;
	if(load>>extra)
	return false;}

	if(t_playerFloor<1||t_playerFloor>NUM_FLOORS||t_playerRoom<1||t_playerRoom>ROOMS_PER_FLOOR
		||t_energy<0||t_energy>MAX_ENERGY||t_time<0||t_time>MAX_TIME||t_inventoryCount<0||t_inventoryCount>MAX_INVENTORY_CAPACITY
		||t_emergencyTripsLeft<0||t_emergencyTripsLeft>3)
		return false;

	for(int i=0;i<MAX_INVENTORY_CAPACITY;i++)
	{ char c=(char)t_inventory[i];
		if(c!=ENT_NONE && c!=ENT_MASTER_KEY  && c!=ENT_ENERGY_PACK && c!=ENT_EMERGENCY_TOOLKIT && c!=ENT_CLUE_4  && c!=ENT_FUSE && c!=ENT_CAT && c!=ENT_CONTROL_PANEL && c!=ENT_LIFT_PASS  && c!=ENT_PASSENGER && c!= ENT_MEDICAL_KIT && c!=ENT_EMERGENCY_CARD && c!= ENT_CLUE_2 && c!= ENT_CLUE_7 && c!= ENT_CABINET_TRAIN_KEY && c!= ENT_CAT_CARRIER && c!=ENT_OBSERVATION_TOKEN)
	    {
		return false;}
	}

	for(int i=0;i<NUM_OBJECTIVES;i++)
	{ if(t_objectives[i]!=0&&t_objectives[i]!=1)
	return false;
	}
	for(int i=0;i<NUM_FLOORS;i++)
	{ for(int j=0;j<ROOMS_PER_FLOOR;j++)
	{  if(t_entityCounts[i][j]<0||t_entityCounts[i][j]>MAX_ENTITIES_PER_ROOM)
	    return false;
	   for(int k=0;k<MAX_ENTITIES_PER_ROOM;k++)
	    { 	char c=(char)t_roomEntities[i][j][k];
		if(c!=ENT_NONE && c!= ENT_MASTER_KEY  && c!=ENT_ENERGY_PACK && c!=ENT_EMERGENCY_TOOLKIT && c!=ENT_CLUE_4  && c!=ENT_FUSE && c!=ENT_CAT && c!=ENT_CONTROL_PANEL && c!=ENT_LIFT_PASS  && c!=ENT_PASSENGER && c!= ENT_MEDICAL_KIT && c!=ENT_EMERGENCY_CARD && c!= ENT_CLUE_2 && c!= ENT_CLUE_7 && c!= ENT_CABINET_TRAIN_KEY && c!= ENT_CAT_CARRIER && c!=ENT_OBSERVATION_TOKEN)
	    {cout << (int)c; 
		return false;}
		}
	}
	}
	char extra;
	if (load >> extra) return false;
	playerFloor=t_playerFloor;
	playerRoom=t_playerRoom;
	energy=t_energy;
	time=t_time;
	score=t_score;
	inventoryCount=t_inventoryCount;
	emergencyTripsLeft=t_emergencyTripsLeft;
	for(int i=0;i<MAX_INVENTORY_CAPACITY;i++)
	{ 
	    inventory[i]=(char)t_inventory[i];
	}
	for(int i=0;i<NUM_OBJECTIVES;i++)
	{ 
	objectives[i]=(bool)t_objectives[i];
	}
	for(int i=0;i<NUM_FLOORS;i++)
	{ for(int j=0 ;j<ROOMS_PER_FLOOR;j++)
	{ entityCounts[i][j]=t_entityCounts[i][j];
	   for(int k=0;k<MAX_ENTITIES_PER_ROOM;k++)
	   { roomEntities[i][j][k]=(char)t_roomEntities[i][j][k];
	   }
	}
	}
	return true;
}
void writeGameSummaryReport(const char*filename,int score,int remainingEnergy,int remainingTime,const bool objectives[NUM_OBJECTIVES],bool victory,const char* const* auditLog,int auditCount)
{
	if(filename==nullptr)
	{ return;
	}
	ofstream write(filename);
	if(!write)
	{ return;
	}
	const char* objNames[NUM_OBJECTIVES]={"MASTER KEY COLLECTED","CLUE 4 COLLECTED",
	"CLUE 2 COLLECTED","CLUE 7 COLLECTED","CABINET UNLOCKED","TRAIN KEY COLLECTED",
	"FUSE COLLECTED","FUSE INSTALLED","LIFT PASS COLLECTED","LIFT TWO STARTED","PASSENGER RESCUED",
	"CAT CARRIER COLLECTED","CAT SECURED","TRAIN PREPARED","MISSION WON","MISSION FAIL" };
	write<<"THE LAST TRAIN -GAME SUMMARY REPORT"<<endl;
	write<<"===================================\n"<<endl;
	if(victory)
	 {
	 write<<"RESULT : VICTORY\n";}
	 else if(remainingEnergy<=0 ||remainingTime<=0||objectives[OBJ_MISSION_FAILED])
	{
	  write<<"RESULT : DEFEAT\n";}
	  else{
		write<<"RESULT : QUIT(not completed)\n";
	  }
	 write<<"FINAL SCORE : "<<score<<endl;
	 write<<"REMAINING ENERGY : "<<remainingEnergy<<endl;
	 write<<"REMAINING TIME : "<<remainingTime<<endl;
	 write<<endl;
	 write<<"OBJECTIVES LIST "<<endl;
	 write<<"====================================\n"<<endl;
	 for(int i=0;i<NUM_OBJECTIVES;i++)
	 { 
	  write<<"[";
	   if(objectives[i]==1) 
	  { write<<"o";}
	   else
	  {  write<<" ";
 } 	  
   write<<"]"<<objNames[i]<<endl;  
	 }
 write<<"\nSESSION AUDIT\n";
 write<<"========================================"<<endl;
 if(auditLog !=nullptr)
 {
	for(int i=0;i<auditCount;i++)
	{if(auditLog[i]!=nullptr)
	   write<<auditLog[i]<<endl;}
 }
	 write.close(); 
}