#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include<iostream>
using namespace std;

// Modular simulation loop using primitive variables
bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational)
                       {
                        if(targetFloor<1 || targetFloor>NUM_FLOORS || targetRoom<1 || targetRoom>ROOMS_PER_FLOOR)
                        {
                            return false;
                        }
                        char conn_type;
                       
                        if(isDirectlyConnected(currentFloor,currentRoom,targetFloor,targetRoom,horizontalConn,
                            conn_type)){
                                if(!canTraverse( targetFloor,targetRoom,conn_type,
                                  inventory,inventoryCount,
                                  emergencyTripsLeft,lift2Operational)){
                                       return false;
                                                      }

                           if(conn_type==CONN_WINDOW)
                           {
                            applyResourceDelta(energy,time, COST_MOVE_WINDOW_ENERGY, COST_MOVE_WINDOW_TIME);
                           }                        
                           if(conn_type==CONN_DOOR || conn_type==CONN_LOCKED_DOOR|| conn_type == '1')
                           {
                             applyResourceDelta(energy,time,COST_MOVE_ORDINARY_ENERGY, COST_MOVE_ORDINARY_TIME);
                           }
                            currentFloor=targetFloor;
                            currentRoom=targetRoom;
                            return true;
                        }
                      
                      if((currentFloor==1 && currentRoom==1&&targetFloor==2 && targetRoom==1)||
                      (currentFloor==2 && currentRoom==1&&targetFloor==1 && targetRoom==1)){
                        applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY,COST_MOVE_ORDINARY_TIME);
                                      currentFloor=targetFloor;
                                      currentRoom=targetRoom; 
                                      return true;                     
                                                            
                      }
                        
                      if((currentFloor==2 && currentRoom==1&&targetFloor==3 && targetRoom==1)||
                      (currentFloor==3 && currentRoom==1&&targetFloor==2 && targetRoom==1)){
                        applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY,COST_MOVE_ORDINARY_TIME);
                                      currentFloor=targetFloor;
                                      currentRoom=targetRoom; 
                                      return true; 
                      }
                        if((currentFloor==4 && currentRoom==1&&targetFloor==5 && targetRoom==1)||
                      (currentFloor==5 && currentRoom==1&&targetFloor==4 && targetRoom==1)){
                        applyResourceDelta(energy, time, COST_MOVE_ORDINARY_ENERGY,COST_MOVE_ORDINARY_TIME);
                                      currentFloor=targetFloor;
                                      currentRoom=targetRoom; 
                                      return true; 
                      }
                    
                      if((currentFloor==1 && targetFloor==2)||(currentFloor==2 && targetFloor==1))
                      {
                        if((currentRoom== 2 || currentRoom == 3) &&(targetRoom==2 || targetRoom==3))
                        {
                            applyResourceDelta(energy,time,COST_MOVE_LIFT_ENERGY,COST_MOVE_LIFT_TIME);
                            currentFloor=targetFloor;
                            currentRoom=targetRoom;
                            return true;
                        }
                      }
                   
                      if(currentRoom==4&&targetRoom==4&&(currentFloor==2||currentFloor==4||currentFloor==5)&&(targetFloor==2||targetFloor==4|| targetFloor==5)&&currentFloor!=targetFloor){
                                                    if(lift2Operational)
                                                    {
                                                        if(hasItem(inventory,inventoryCount,ENT_LIFT_PASS))
                                                        {
                                                            applyResourceDelta(energy,time,COST_MOVE_LIFT_ENERGY,COST_MOVE_LIFT_TIME);
                                                            currentFloor=targetFloor;
                                                            currentRoom=targetRoom;
                                                            return true;
                                                        }
                                                    }
                                                    // emergency operation
                                                  else
                                                  {
                                                    if(hasItem(inventory,inventoryCount,ENT_EMERGENCY_CARD)&&emergencyTripsLeft>0)
                                                    {
                                                        applyResourceDelta(energy,time,COST_MOVE_LIFT_ENERGY,COST_MOVE_LIFT_TIME);
                                                        emergencyTripsLeft--;
                                                        currentFloor=targetFloor;
                                                        currentRoom=targetRoom;
                                                        return true;
                                                    }

                                                  }
                                                return false;
                      
                                              }
                                              return false;
                      }
 bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score){
              
                 int F_i=currentFloor-1;
                 int R_i=currentRoom-1;
                 if(entityCount==0)
                 {
                  cout<<"room empty"<<endl;
                 }
             
                 for(int i=0;i<entityCount;i++){
                  char object=roomEntities[F_i][R_i][i];
                  cout<<"The player founded"<<object<<endl;
             
                  if(object==ENT_CLUE_4 && objectives[OBJ_CLUE_4]==false)
                  {
                    objectives[OBJ_CLUE_4]=true;
                    applyScoreDelta(score,SCORE_CLUE_FOUND);

                  }
                    if(object==ENT_CLUE_2 && objectives[OBJ_CLUE_2]==false)
                  {
                    objectives[OBJ_CLUE_2]=true;
                    applyScoreDelta(score,SCORE_CLUE_FOUND);

                  }
                    if(object==ENT_CLUE_7 && objectives[OBJ_CLUE_7]==false)
                  {
                    objectives[OBJ_CLUE_7]=true;
                    applyScoreDelta(score,SCORE_CLUE_FOUND);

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
                          bool objectives[NUM_OBJECTIVES]){
                            bool consume = false;
                            int f_indx = currentFloor - 1;
                            int r_indx = currentRoom - 1;
                            int found = -1;
                            if(currentFloor < 1 || currentFloor > NUM_FLOORS || currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR){
                                cout << "Floor or room number not in range" << endl;
                                return false;
                            }
                            if(entityCount <= 0 || entityCount > MAX_ENTITIES_PER_ROOM){
                              cout << "Invalid Entity Count." << endl;
                              return false;
                            }
                            for(int k = 0; k < entityCount; k++){
                                if(roomEntities[f_indx][r_indx][k] == itemSymbol){
                                    found = k;
                                    break;
                                }
                            
                            }
                            if(found == -1){
                                cout << "Item not found in this room." << endl;
                                return false;
                            }
                            if(itemSymbol == ENT_CAT || itemSymbol == ENT_CONTROL_PANEL || itemSymbol == ENT_CLUE_2 || itemSymbol == ENT_CLUE_4 || itemSymbol == ENT_CLUE_7 || itemSymbol == ENT_PASSENGER){
                                cout << "This itemm cant be collected." << endl;
                                return false;

                            }
                            if(itemSymbol == ENT_CABINET_TRAIN_KEY && !objectives[OBJ_CABINET_UNLOCKED]){
                                cout <<"Cabinet Locked . Clues not collected"<<endl;
                                return false;
                            }
                            
                            if(itemSymbol == ENT_EMERGENCY_TOOLKIT || itemSymbol == ENT_ENERGY_PACK || itemSymbol == ENT_OBSERVATION_TOKEN){

                                consume = true; 
                            }
                            if(!(consume) && inventoryCount >= MAX_INVENTORY_CAPACITY)
                            {
                              cout << "Inventory full." << endl;
                                return false;
                            }
                            applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
                            for(int i = found ; i < entityCount - 1; i++){
                                roomEntities[f_indx][r_indx][i] = roomEntities[f_indx][r_indx][i+1];                            
                            }
                            entityCount--;
                            roomEntities[f_indx][r_indx][entityCount] = ENT_NONE;
                            if(itemSymbol == ENT_ENERGY_PACK){
                                applyResourceDelta(energy, time , BONUS_ENERGY_PACK, 0);
                                cout << "Energy Pack Collected." <<endl;

                            }
                            else if(itemSymbol == ENT_OBSERVATION_TOKEN){
                                applyResourceDelta(energy, time ,0,BONUS_OBSERVATION_TOKEN);
                                cout << "Observation token collected." <<endl;
                            }
                            else if(itemSymbol == ENT_EMERGENCY_TOOLKIT){
                                applyResourceDelta(energy, time ,BONUS_EMERGENCY_TOOLKIT,0);
                                cout << "Emergency Toolkit collected." <<endl;
                            }
                            else{
                               addItem(inventory, inventoryCount, itemSymbol);
                               if(itemSymbol == ENT_CAT_CARRIER){
                                objectives[OBJ_CAT_CARRIER] = true;
                               }
                               else if(itemSymbol == ENT_FUSE){
                                objectives[OBJ_FUSE_COLLECTED] = true;

                                }
                                else if(itemSymbol == ENT_MASTER_KEY){
                                    objectives[OBJ_MASTER_KEY] = true;
                                    applyScoreDelta(score, SCORE_KEY_COLLECT);
                                }
                                else if(itemSymbol == ENT_LIFT_PASS){
                                  objectives[OBJ_LIFT_PASS] = true;
                                  applyScoreDelta(score, SCORE_LIFT_PASS);
                                  if(objectives[OBJ_FUSE_INSTALLED]){
                                    objectives[OBJ_LIFT2_ACTIVE] = true;
                                  }
                                }
                                else if(itemSymbol == ENT_CABINET_TRAIN_KEY){
                                    objectives[OBJ_TRAIN_KEY] = true;
                                    applyScoreDelta(score, SCORE_TRAIN_KEY);
                                }
                                cout << "Item collected." << itemSymbol << endl;
                                
                               }
                               return true;
                            }

bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]){
                        
                        
                      if(currentRoom == 4 && currentFloor == 3 && itemSymbol == ENT_FUSE ){
                        if(!(installFuseControlPanel(inventory, inventoryCount, objectives, score))){
                          return false;
                        }
                        else{
                          applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                          return true;
                        }
                        
                      }
                      if(currentRoom == 3 && currentFloor == 3 && itemSymbol == ENT_CAT_CARRIER){
                        if(!objectives[OBJ_CAT_SECURED] && hasItem(inventory, inventoryCount, ENT_CAT_CARRIER)){
                          removeItem(inventory, inventoryCount, ENT_CAT_CARRIER);
                          objectives[OBJ_CAT_SECURED] = true;
                          applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY,COST_ITEM_USE_TIME);
                          applyScoreDelta(score, SCORE_SECURE_CAT);
                          return true;
                        }
                        else {
                          return false;
                        }
                        }
                      if(currentRoom == 2 && currentFloor == 5  && itemSymbol == ENT_CABINET_TRAIN_KEY){
                        if(objectives[OBJ_PASSENGER_RESCUED] && objectives[OBJ_CAT_SECURED] && hasItem(inventory, inventoryCount, ENT_CABINET_TRAIN_KEY)){
                            removeItem(inventory, inventoryCount, ENT_CABINET_TRAIN_KEY);
                            objectives[OBJ_MISSION_WON] = true;
                            objectives[OBJ_TRAIN_PREPARED] = true;
                            applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                            applyScoreDelta(score, SCORE_MISSION_VICTORY);
                            applyScoreDelta(score, SCORE_PREPARE_TRAIN);
                            return true;
                        }
                        else{
                          return false;
                        }
                      }
                      if(currentRoom == 1 && currentFloor == 4 && itemSymbol == ENT_MEDICAL_KIT){
                        if(!objectives[OBJ_PASSENGER_RESCUED] && hasItem(inventory, inventoryCount, ENT_MEDICAL_KIT)){
                          removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);
                          objectives[OBJ_PASSENGER_RESCUED] = true;
                          applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                          applyScoreDelta(score , SCORE_RESCUE_PASSENGER);
                          return true;
                        
                        }
                        else{
                          return false;
                        }
                      }
                      cout << "You Cant used this item" <<endl;
                      return false;

                      }



bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]){
  if(energy <= 0 || time <= 0){
    return true;
  }
  else if(objectives[OBJ_MISSION_WON] || objectives[OBJ_MISSION_FAILED]){
    
    return true;
  }
  else{
    return false;
  }

}

bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount){
                                  if(currentFloor!=5 || currentRoom!=1)
                                  {
                                    return false;
                                  }
                                  if(objectives[OBJ_CABINET_UNLOCKED])
                                  {
                                    return false;
                                  }
                                  if(!objectives[OBJ_CLUE_4]||!objectives[OBJ_CLUE_2]||!objectives[OBJ_CLUE_7])
                                  {
                                    return false;
                                  }
                                  if((code == nullptr|| *(code+0) != '4' ||*(code+1) != '2'||*(code+2) != '7' ||*(code+3) != '\0'))
                                  {
                                    return false;
                                  }
                                  if(entityCount<0 || entityCount>MAX_ENTITIES_PER_ROOM)
                                  {
                                    return false;
                                  }
                                  int found=-1;
                                  for(int i=0;i<entityCount;i++)
                                  {
                                    if(roomEntities[4][0][i]==ENT_CABINET_TRAIN_KEY)
                                    {
                                            found=i;
                                            break;
                                    }
                                  }
                                  if(found==-1)
                                  {
                                    return false;
                                  }
                                  objectives[OBJ_CABINET_UNLOCKED]=true;
                                  applyScoreDelta(score,SCORE_CABINET_UNLOCK);
                                  return true;
                                }
void runSimulation(int& playerFloor, int& playerRoom,
                   int& energy, int& time, int& score,
                   char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                   bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                   char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                   char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                   int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
                       char moveCommand[20]="Move";
                       char inspectCommand[20]="Inspect";
                       char collectCommand [20]="Collect";
                       char UseCommand [20]="use";
                       char UnlockCommand [20]="Unlock";
                       char saveCommand [20]="save";
                       char loadCommand [20]="load";
                       char quitCommand [20]="quit";
                       for(;;){
                        if (checkEndConditions(energy, time, objectives)){
                                  if (!objectives[OBJ_MISSION_WON]) {
                                      objectives[OBJ_MISSION_FAILED] = true;
                                    }
                                     writeGameSummaryReport("./out/game_summary.txt", score, energy, time,
                                      objectives, objectives[OBJ_MISSION_WON]);
                                        if(objectives[OBJ_MISSION_WON]){ 
                                          cout << "Mission completed" << endl;
                                        }
                                        else{
                                          cout << "Mission failed" << endl;
                                          
                                        }
                                        break;
                                          
                                      }
                           renderAsciiBuilding(playerFloor, playerRoom);
                            renderDashboard(playerFloor, playerRoom, energy, time, score, inventory, inventoryCount, emergencyTripsLeft);
                            renderObjectivesChecklist(objectives);
                            renderRoomDetails(playerFloor, playerRoom, roomEntities, entityCounts[playerFloor - 1][playerRoom - 1]);
                             char command[20]={ };
                             cout<<"enter the command: ";
                             cin>>command;
                             int i;
                             for(i=0;command[i]!='\0' && moveCommand[i]!='\0' ;i++){
                              if(command[i]!=moveCommand[i]){
                                break;
                              }
                             }
                             if(command[i]=='\0'&& moveCommand[i]=='\0')
                              {
                                   int targetFloor,targetRoom;
                                   cout<<"enter the target floor"<< endl;
                                   cin>>targetFloor;
                                   cout<<"enter the target room" << endl;
                                   cin>>targetRoom;
                                   if(!handleMoveCommand(targetFloor,targetRoom,playerFloor,playerRoom,energy,time,horizontalConn,
                                   inventory,inventoryCount,emergencyTripsLeft,objectives[OBJ_LIFT2_ACTIVE])){
                                    cout << "Cannot move to F"<<targetFloor<<"-R"<<targetRoom<<endl;
                                   }
                                              continue;     
                             }
                              for(i=0;command[i]!='\0' && inspectCommand[i]!='\0' ;i++){
                              if(command[i]!=inspectCommand[i]){
                                break;
                              }
                            }
                                if(command[i]=='\0' && inspectCommand[i]=='\0'){
                         handleInspectCommand(playerFloor,playerRoom,energy,time,roomEntities,entityCounts[playerFloor-1][playerRoom-1],
                               objectives,score);
                                              continue;
                                  
                                }
                                 for(i=0;command[i]!='\0' && collectCommand[i]!='\0';i++){
                              if(command[i]!=collectCommand[i]){
                                break;
                              }
                            }
                                if(command[i]=='\0' && collectCommand[i]=='\0'){
                                  char itemSymbol;
                                  cout<<"Enter the item symbol";
                                  cin>>itemSymbol;
                               if (handleCollectCommand(itemSymbol, playerFloor, playerRoom, energy, time, score,
                                    roomEntities, entityCounts[playerFloor - 1][playerRoom - 1],
                                     inventory, inventoryCount, objectives)) {
                                    if (itemSymbol == ENT_EMERGENCY_CARD) {
                                            emergencyTripsLeft = 3;
                                           }
                                    }
                                              continue;
                                }
                                  for(i=0;command[i]!='\0' && UseCommand[i]!='\0' ;i++){
                              if(command[i]!=UseCommand[i]){
                                break;
                              }
                            }
                                if(command[i]=='\0' && UseCommand[i]=='\0'){
                                  char itemSymbol;
                                  cout<<"Enter the item symbol";
                                  cin>>itemSymbol;
                         handleUseCommand(itemSymbol,playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives);
                                              continue;    
                                }
                                for(i=0;command[i]!='\0' && UnlockCommand[i]!='\0' ;i++){
                              if(command[i]!=UnlockCommand[i]){
                                break;
                              }
                            }
                                if(command[i]=='\0' && UnlockCommand[i]=='\0'){
                                  char code[20]={ };
                                  cout<<"Enter the code";
                                  cin>>code;
                         handleUnlockCabinetCommand(code,playerFloor,playerRoom,objectives,score,roomEntities,entityCounts[playerFloor-1][playerRoom-1]);
                                              continue;
                                }
                                for(i=0;command[i]!='\0' && saveCommand[i]!='\0';i++){
                              if(command[i]!=saveCommand[i]){
                                break;
                              }
                            }
                                if(command[i]=='\0' && saveCommand[i]=='\0'){
                        if(saveGameStateToFile("./out/savegame.txt",playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,
                        emergencyTripsLeft,roomEntities,entityCounts)){
                                              cout<<"Game saved sucessfully"<< endl;
                                  }
                                  else{
                                    cout<<"Failed"<< endl;
                                }
                                continue;
                                }  
                                for(i=0;command[i]!='\0' && loadCommand[i]!='\0' ;i++){
                              if(command[i]!=loadCommand[i]){
                                break;
                              }
                            }
                                if(command[i]=='\0' && loadCommand[i]=='\0'){
                        if(loadGameStateFromFile("./out/savegame.txt",playerFloor,playerRoom,energy,time,score,inventory,inventoryCount,objectives,
                        emergencyTripsLeft,roomEntities,entityCounts))
                                              cout<<"Game loaded sucessfully"<< endl;
                                              
                                  
                            else{
                              cout<<"Loding failed"<< endl;
                            }
                             continue;
                                }
                                 for(i=0;command[i]!='\0' && quitCommand[i]!='\0' ;i++){
                              if(command[i]!=quitCommand[i]){
                                break;
                              }
                            }
                                if(command[i]=='\0' && quitCommand[i]=='\0'){
                                              cout<<"Existing the game"<< endl;  
                                              break;             
                                  }
                                
                            
                            }
                      }