#include "logger.h"
#include "util.h"
#include "level.h"
#include<iostream>
#include<fstream>
using namespace std;

// File persistence for savegame.txt and game_summary.txt using primitive variables
// State Persistence using primitive variables
bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
             ofstream file(filename);
             if(!file.is_open()){
                return false;
             }
             if(playerFloor<1 || playerFloor>5 || playerRoom<1 || playerRoom>4){
                 return false;}

    if(inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY)
     {
        return false;
     }
                file<<playerFloor<<" "<<playerRoom<<" "<<energy<<" "<<time<<" "<<score<<" "<<inventoryCount<<" "<<endl;
                  for(int i=0;i<inventoryCount;i++){
                    file<<inventory[i];
                  }
                  file<<"\n"<<emergencyTripsLeft<<endl;
                  for (int i=0;i<NUM_OBJECTIVES;i++)
                          {
                    file<<objectives[i]<<" ";
                  }
                  file << "\n";
                  for(int i=0;i<NUM_FLOORS;i++)
                   {for(int j=0;j<ROOMS_PER_FLOOR;j++){
                     file<<entityCounts[i][j]<< " ";
                      for(int k=0;k<entityCounts[i][j];k++)
                      {
                        file<<roomEntities[i][j][k]<<" ";
                      }
                           file<<endl;
                    }
                   }
                    file.close();
                    return true;
                  }
                        bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
                                    ifstream file(filename);
                                    if(!file.is_open()){
                                      return false;
                                                     }
                                      if(playerFloor<1 || playerFloor>5 || playerRoom<1 || playerRoom>4){
                                                  return false;}                
                                    file>>playerFloor>>playerRoom>>energy>>time>>score>>inventoryCount; 
                                    for(int i = 0; i<MAX_INVENTORY_CAPACITY; i++){
                                      inventory[i] = ENT_NONE;
                                    }
                                     for(int i=0;i<inventoryCount;i++){
                                        file>>inventory[i];
                                                              } 
                                        if(inventoryCount<0 || inventoryCount >MAX_INVENTORY_CAPACITY)
                                        {
                                          return false;
                                        }                      
                                       file>>emergencyTripsLeft; 
                                        for (int i=0;i<NUM_OBJECTIVES;i++)
                                        {
                                           file>>objectives[i];
                                                                 } 
                                        if(inventoryCount<0 || inventoryCount>MAX_INVENTORY_CAPACITY){
                                          return false;
                                        }                          
                                        for(int i=0;i<NUM_FLOORS;i++){
                                       
                                          for(int j=0;j<ROOMS_PER_FLOOR;j++){
                                            file>>entityCounts[i][j];
                                              for(int k=0;k<entityCounts[i][j];k++)
                                         {
                                             file>>roomEntities[i][j][k];
                                                                  }
                                                             }
                                                if(file.fail()){
                                                  return false;
                                                }            
                                             
                                                } 
                                                file.close();
                                                return true;   
                           }
              void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory){
                               ofstream file(filename);
                               if(!file.is_open()){
                                   return;
                                  }
                                  if(victory)
                                  {
                                    file<<"MISSION RESULT:VICTORY"<<endl;
                                  }
                                  else{
                                     file<<"MISSION RESULT:LOSE"<<endl;
                                  }
                                  file<<"Final score"<<score<<endl;
                                  file<<"Remaining energy"<<remainingEnergy<<endl;
                                  file<<"Remaining time"<<remainingTime<<endl;
                                  file<<endl;
                                  file<<"Objective status"<<endl;
                                  file<<"Master key:"<<objectives[OBJ_MASTER_KEY]<<endl;
                                  file<<"Clue 4:"<<objectives[OBJ_CLUE_4]<<endl;
                                  file<<"Clue 2:"<<objectives[OBJ_CLUE_2]<<endl;
                                  file<<"Clue 7:"<<objectives[OBJ_CLUE_7]<<endl;
                                  file<<"Cabinet Unlocked:"<<objectives[OBJ_CABINET_UNLOCKED]<<endl;
                                  file<<"Train key:"<<objectives[OBJ_TRAIN_KEY]<<endl;
                                  file<<"Fuse Collected:"<<objectives[OBJ_FUSE_COLLECTED]<<endl;
                                  file<<"Fuse Installed:"<<objectives[OBJ_FUSE_INSTALLED]<<endl;
                                  file<<"Lift pass:"<<objectives[OBJ_LIFT_PASS]<<endl;
                                  file<<"Lift 2 activated:"<<objectives[OBJ_LIFT2_ACTIVE]<<endl;
                                  file<<"Passanger rescued:"<<objectives[OBJ_PASSENGER_RESCUED]<<endl;
                                  file<<"Cat carrier collected:"<<objectives[OBJ_CAT_CARRIER]<<endl;
                                  file<<"Cat secured:"<<objectives[OBJ_CAT_SECURED]<<endl;
                                  file<<"Train prepared:"<<objectives[OBJ_TRAIN_PREPARED]<<endl;
                                  file<<"Mission Won:"<<objectives[OBJ_MISSION_WON]<<endl;
                                  file<<"Mission failed :"<<objectives[OBJ_MISSION_FAILED]<<endl;
                                  file.close();
                            }
                   