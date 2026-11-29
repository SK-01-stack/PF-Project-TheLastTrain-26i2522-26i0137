#include "viewer_iface.h"
#include "util.h"
#include <iostream>
#include "level.h"
using namespace std;
void renderDashboard(int playerFloor, int playerRoom, int energy, int time, int score,
                     const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                     int emergencyTripsLeft){
                        printHeader("PLAYER STATUS DASHBOARD");
                        cout << "You are cuurently: F" << playerFloor << "R" << playerRoom << endl;
                        cout << "Score: " << score << "/520" << endl;
                        cout << "Energy: " << energy << "/100" << endl;
                        cout << "Time: " << time << "/100" << endl;
                        cout << "Emergency Trips Left: " << emergencyTripsLeft << endl;
                        cout << "Inventory: ";
                        if(inventoryCount == 0){
                            cout << "Empty" << endl;
                        }
                        else{
                            for(int i = 0; i< inventoryCount; i++){
                                cout << getEntityName(inventory[i]);
                                if(i < inventoryCount - 1){
                                    cout << ", ";
                                }
                                else{
                                    cout << endl;
                                }
                            }
                        }
                    }

void renderRoomDetails(int floor, int room,
                       const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                       int entityCount){
                          if(floor < 1 || floor > NUM_FLOORS || room < 1 || room > ROOMS_PER_FLOOR || entityCount <= 0||entityCount>MAX_ENTITIES_PER_ROOM){
                            cout << "No Items to collect in this room." <<endl;
                            return;
                        }
                        cout << "Room Details for F" << floor << "R" << room << ":" << endl;
                        for(int i = 0; i < entityCount; i++){
                            char sym = roomEntities[floor - 1][room - 1][i];
                            cout << "Entity" << i+1 << ": " << sym << " - " << getEntityName(sym) << endl;
                        }
                      

                       }

void renderAsciiBuilding(int playerFloor, int playerRoom){
    printHeader("ASCII BUILDING MAP");
    for(int i = NUM_FLOORS - 1; i>=0 ; i--){
        for(int j = 0; j < ROOMS_PER_FLOOR; j++){
            if(i == playerFloor - 1 && j == playerRoom - 1){
                cout << "[" << "F"<<i+1<<" {P}" << " R" << j+1 << "]";
            }
            else{
                cout << "[" << "F" << i+1 << " R" << j+1<< "]";
            }
        }
        cout << endl;

    }
}


void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
    printHeader("OBJECTIVES CHECKLIST");
  for(int i = 0; i < NUM_OBJECTIVES; i++){
            switch(i){
                case OBJ_MASTER_KEY:  
                    cout << "Objective 1: Collect Master Key" << endl;
                    break;
                case OBJ_CLUE_4:
                    cout << "Objective 2: Find Clue 4" << endl;
                    break;         
                case OBJ_CLUE_2:
                    cout << "Objective 3: Find Clue 2" << endl;
                    break;        
                case OBJ_CLUE_7:
                    cout << "Objective 4: Find Clue 7" << endl;
                    break;          
                case OBJ_CABINET_UNLOCKED:
                    cout << "Objective 5: Unlock Cabinet" << endl;
                    break; 
                case OBJ_TRAIN_KEY:
                    cout << "Objective 6: Collect Train Key" << endl;
                    break;
                case OBJ_FUSE_COLLECTED:
                    cout << "Objective 7: Collect Fuse" << endl;
                    break;   
                case OBJ_FUSE_INSTALLED:   
                    cout << "Objective 8: Install Fuse" << endl;
                    break;
                case OBJ_LIFT_PASS:  
                    cout << "Objective 9: Collect Lift Pass" << endl;
                    break;      
                case OBJ_LIFT2_ACTIVE:  
                    cout << "Objective 10: Activate Lift 2 " << endl;
                    break;   
                case OBJ_PASSENGER_RESCUED:
                    cout << "Objective 11: Rescue Passenger" << endl;
                    break;
                case OBJ_CAT_CARRIER:       
                    cout << "Objective 12: Collect Cat Carrier" << endl;
                    break;
                case OBJ_CAT_SECURED:      
                    cout << "Objective 13: Secure Cat" << endl;
                    break;
                case OBJ_TRAIN_PREPARED:    
                cout << "Objective 14: Prepare Train" << endl;
                    break;
                case OBJ_MISSION_WON:      
                    cout << "Objective 15: Mission Won" << endl;
                    break;
                case OBJ_MISSION_FAILED: 
                    cout << "Objective 16: Mission Failed" << endl;
                    break;       
    }
    if(objectives[i]){
            cout << "Objective " << i+1 << ": Completed" <<endl;
        }
        else{
            cout << "Objective " << i+1 << ": Not Completed" <<endl;
        }
}

      
        
}


// Terminal UI and dashboard rendering using primitive parameters