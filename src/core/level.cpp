
// Modular implementation using primitive arrays for map parsing and verification
#include<fstream>
#include "util.h"
#include"level.h"
#include "state.h"
#include"physics.h"
#include"config.h"
using namespace std;
bool loadBuildingMap(const char* filename,char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1],char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{ if(filename==nullptr)
return false;
ifstream read(filename);
	 if(!read)
	 { 
	 return false;
	 }
    for(int i=0;i<NUM_FLOORS;i++)
     {
	 for(int j=0;j<ROOMS_PER_FLOOR-1;j++)
       horizontalConn[i][j]=CONN_NONE;
   }
   for(int i=0;i<NUM_FLOORS;i++)
   {for(int j=0;j<ROOMS_PER_FLOOR;j++)
       {
		 entityCounts[i][j]=0;
	for(int k=0;k<MAX_ENTITIES_PER_ROOM;k++)
	{
		roomEntities[i][j][k]=ENT_NONE;
	}
	}
   }
   char line[MAX_LINE_LEN];
   bool floorPass[NUM_FLOORS]={false};
   int floorsRead=0;
   while(read.getline(line,MAX_LINE_LEN)&&floorsRead<NUM_FLOORS)
   { 
   	 int floor=-2;
   	 int conn=0;
   	 for(int i=0;line[i]!='\0';i++)
   	 {
	 if(line[i]=='F'&&(line[i+1]>='1'&&line[i+1]<='5'))
   	   {
	   floor=line[i+1]-'1';
	 break;}
	 }
	 if(floor==-2) continue;
	 if (floorPass[floor]) { read.close();return false; }
	 floorPass[floor]=true;
	 for(int i=0;line[i]!='\0'&&(conn<ROOMS_PER_FLOOR-1);i++)
	 {  
	    if(line[i]=='D'||line[i]=='W'||line[i]=='#')
	       {
		   horizontalConn[floor][conn]=line[i];
		   conn++;}
	    else if(line[i]=='L')
	    {  if(line[i+1]>='0'&&line[i+1]<='9')
		    {
			  conn++;
			  i++;} 
		   else
		   { horizontalConn[floor][conn]=line[i];
	       conn++;
		   }
		}
	 }
	 if(!read.getline(line,MAX_LINE_LEN))
	 {
		read.close();
	 	return false;
	 } 
	  int room=-2;
	  if(floor==3)
	  room=-1;
	  for(int i=0;line[i]!='\0';i++)
	  {
	  	if(line[i]=='|')
	  	{
	  	 room++;
		  }
		else if(room>=0&&room<ROOMS_PER_FLOOR)
		{
			if(line[i]==ENT_MASTER_KEY||line[i]==ENT_ENERGY_PACK||line[i]==ENT_EMERGENCY_TOOLKIT||line[i]==ENT_CONTROL_PANEL||line[i]==ENT_CLUE_4
			||line[i]==ENT_FUSE||line[i]==ENT_CAT||line[i]==ENT_LIFT_PASS||line[i]==ENT_PASSENGER||line[i]==ENT_MEDICAL_KIT||line[i]==ENT_EMERGENCY_CARD
			||line[i]==ENT_CLUE_2||line[i]==ENT_CLUE_7||line[i]==ENT_CABINET_TRAIN_KEY||line[i]==ENT_CAT_CARRIER||line[i]==ENT_OBSERVATION_TOKEN)
			{ int count=entityCounts[floor][room];
			if(count<MAX_ENTITIES_PER_ROOM)
			   { 
			    roomEntities[floor][room][count]=line[i];
			    entityCounts[floor][room]++;
			   }
			   
			}
		}
	  }
	  floorsRead++;
   } 
   for(int i=0;i<NUM_FLOORS;i++)
   {
	if(floorPass[i]==0)
	{  read.close();
	return false;}
   }
   if(entityCounts[0][3]<MAX_ENTITIES_PER_ROOM)
   {
	 roomEntities[0][3][entityCounts[0][3]]=ENT_ENERGY_PACK;
	 entityCounts[0][3]++;
   }

   read.close();
   return true;
}
bool loadInitialState(const char* filename,int& playerFloor,int& playerRoom,int& energy,int& time,int& score,char inventory[MAX_INVENTORY_CAPACITY],int& inventoryCount,bool objectives[NUM_OBJECTIVES],int& emergencyTripsLeft)
{
	if(filename==nullptr)
       return false;
	 ifstream read(filename);
	 if(!read)
	 {
	return false;
}
   char line[MAX_LINE_LEN];
   energy=INITIAL_ENERGY;
   time=INITIAL_TIME;
   score=INITIAL_SCORE;
   inventoryCount=0;
   emergencyTripsLeft=0;
   playerFloor=1;
   playerRoom=1;
    for(int i=0;i<NUM_OBJECTIVES;i++)
    {
    	objectives[i]=false;
	}
	for(int i=0;i<MAX_INVENTORY_CAPACITY;i++)
	{ inventory[i]=ENT_NONE;
	}
	while(read.getline(line,MAX_LINE_LEN))
	{
		int col=-1;
		for(int i=0; line[i]!='\0';i++)
		{
		   	 if(line[i]==':')
		   	 {col=i;
		   	 break;
			}
		}
		if(col==-1)
		{continue;
		}
		char key[MAX_LINE_LEN];
		char val[MAX_LINE_LEN];
      int k=0;
      int v=0;
      for(int i=0;i<col && k<MAX_LINE_LEN-1;i++)
        {
          if(line[i]!=' '&& line[i]!='\n'&& line[i]!='\t'&&line[i]!='\r')
          {
          	key[k]=line[i];
          	k++;
		  }
    } 
    key[k]='\0';
    for(int i=col+1;line[i]!='\0' && v<MAX_LINE_LEN-1;i++)
	{  if(line[i]!=' '&& line[i]!='\n'&& line[i]!='\t'&&line[i]!='\r')
	{
		 val[v]=line[i];
		 v++;
	}
	}val[v]='\0';
	  if(stringEquals(key,"INITIAL_ENERGY"))
	  {    if(val[0]=='\0')
		{	read.close();
			return false;}
			energy=0;
			
	      for(int i=0;val[i]!='\0';i++)
	      { if(val[i]<'0'||val[i]>'9')
			{  
				read.close();
			return false;}
	      	energy=10*energy+(val[i]-'0');
		  }
	  }
	  else if(stringEquals(key,"INITIAL_TIME"))
	  { time=0;
		if (val[0] == '\0') { read.close(); return false; }
	      for(int i=0;val[i]!='\0';i++)
	      { if(!(val[i]>='0'&&val[i]<='9'))
			{read.close();return false;}
	      	time=10*time+(val[i]-'0');
		  }
	  }
	  else if(stringEquals(key,"INITIAL_SCORE"))
	  { score=0;
		if (val[0] == '\0') { read.close(); return false; }
	      for(int i=0;val[i]!='\0';i++)
	      {if(!(val[i]>='0'&&val[i]<='9'))
			{read.close();
			return false;}
	      	score=10*score+(val[i]-'0');
		  }
	  }
	  if(stringEquals(key,"PASSENGER_RESCUED"))
	  { if(val[0]=='Y')
	      	objectives[OBJ_PASSENGER_RESCUED]=true;
	      	else
	      	objectives[OBJ_PASSENGER_RESCUED]=false;
		  }
	  if(stringEquals(key,"CAT_RESCUED"))
	  { if(val[0]=='Y')
	      	objectives[OBJ_CAT_SECURED]=true;
	      	else
	      	objectives[OBJ_CAT_SECURED]=false;
		  }
	  if(stringEquals(key,"CABINET_UNLOCKED"))
	  { if(val[0]=='Y')
	      	objectives[OBJ_CABINET_UNLOCKED]=true;
	      	else
	      	objectives[OBJ_CABINET_UNLOCKED]=false;
		  }
	   if(stringEquals(key,"TRAIN_KEY_COLLECTED"))
	  { if(val[0]=='Y')
	      	objectives[OBJ_TRAIN_KEY]=true;
	      	else
	      	objectives[OBJ_TRAIN_KEY]=false;
		  }
	 if(stringEquals(key,"FUSE_INSTALLED"))
	  { if(val[0]=='Y')
	      	objectives[OBJ_FUSE_INSTALLED]=true;
	      	else
	      	objectives[OBJ_FUSE_INSTALLED]=false;
		  }
 if(stringEquals(key,"LIFT_PASS_COLLECTED"))
	  { if(val[0]=='Y')
	      	objectives[OBJ_LIFT_PASS]=true;
	      	else
	      	objectives[OBJ_LIFT_PASS]=false;
		  }
		  if(stringEquals(key,"TRAIN_PREPARED"))
	  { if(val[0]=='Y')
	      	objectives[OBJ_TRAIN_PREPARED]=true;
	      	else
	      	objectives[OBJ_TRAIN_PREPARED]=false;
		  }
		  if (objectives[OBJ_FUSE_INSTALLED] && objectives[OBJ_LIFT_PASS]) objectives[OBJ_LIFT2_ACTIVE] = true;
    }
    if (energy < 0 || energy > MAX_ENERGY || time < 0 || time > MAX_TIME || score < 0)
    {
        read.close();
        return false;
    }
    read.close();
    return true;
}
bool validateStartingRoom(int startFloor,int startRoom,const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR-1])
{ 
	if(startFloor<1||startFloor>NUM_FLOORS)
	{return false;
	}
	if(startRoom<1||startRoom>ROOMS_PER_FLOOR)
    	{return false;
      	}
char inventory[MAX_INVENTORY_CAPACITY]={0};
int inCount=0;
int emergencyTrip=0;
bool lift2=false;
for(int i=1;i<=NUM_FLOORS;i++)
{ for(int j=1;j<=ROOMS_PER_FLOOR;j++)
{if(i==startFloor&&j==startRoom)
     continue;
	 char conn=CONN_NONE;
	 if(isDirectlyConnected(startFloor,startRoom,i,j,horizontalConn,conn))
	 	{    
			if(canTraverse(i,j,conn,inventory,inCount,emergencyTrip,lift2))
			{
				return true;
			}
		}
	}
} return false;
}
const char* getEntityName(char entitySymbol)
{
	if(entitySymbol==ENT_MASTER_KEY)
	 return "Master Key";
	 	else if(entitySymbol==ENT_ENERGY_PACK)
	 return "Energy Pack";
	 else if(entitySymbol==ENT_EMERGENCY_TOOLKIT)
	 return "Emergency Toolkit";
	 else if(entitySymbol==ENT_CLUE_4)
	 return "Clue 4";
	 else if(entitySymbol==ENT_FUSE)
	 return "Fuse";
	 else if(entitySymbol==ENT_CAT)
	 return "Cat";
	 else if(entitySymbol==ENT_CONTROL_PANEL)
	 return "Control Panel";
	 else if(entitySymbol==ENT_LIFT_PASS)
	 return "Lift Pass";
	 else if(entitySymbol==ENT_PASSENGER)
	 return "Passenger";
	 else if(entitySymbol==ENT_MEDICAL_KIT)
	 return "Medical Kit";
	 else if(entitySymbol==ENT_EMERGENCY_CARD)
	 return "Emergency Card";
	 else if(entitySymbol==ENT_CLUE_2)
	 return "Clue 2";
	 else if(entitySymbol==ENT_CLUE_7)
	 return "Clue 7";
	 else if(entitySymbol==ENT_CABINET_TRAIN_KEY)
	 return "Cabinet Train Key";
	 else if(entitySymbol==ENT_CAT_CARRIER)
	 return "Cat Carrier";
	 else if(entitySymbol==ENT_OBSERVATION_TOKEN)
	 return "Observation Token";
	 else if(entitySymbol==ENT_NONE)
	 return "Empty";
	 else
	 return "Invalid Entity";
}


