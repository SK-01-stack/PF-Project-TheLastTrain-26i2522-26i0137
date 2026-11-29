#include "switches.h"
#include "util.h"
#include  "physics.h"

bool canUseLift1(int fromFloor, int toFloor){
    if((fromFloor==1 && toFloor==2)||(fromFloor==2 && toFloor==1))
    {
        return true;
    }
    return false;
}
bool canUseLift2(int fromFloor, int toFloor, bool lift2Operational, int emergencyTripsLeft){
        if (fromFloor==toFloor)
        {
               return false;
        }
        if((fromFloor==2 || fromFloor==4 || fromFloor==5)&&(toFloor==2 || toFloor==4 ||toFloor==5)){
            if(lift2Operational||emergencyTripsLeft>0)
            {
                return true;
            }
        }
        return false;
}
bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount){
    for(int i=0;i<inventoryCount;i++)
    {
        if(inventory[i]==ENT_MASTER_KEY)
        {
            return true;
        }
    }
    return false;
}
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                             bool objectives[NUM_OBJECTIVES], int& score){
                                if(inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY){
                                    return false;
                                }
                                if(objectives[OBJ_FUSE_INSTALLED])
                                {
                                    return false;
                                }
                                int found=-1;
                                for(int i=0;i<inventoryCount;i++)
                                {
                                    if(inventory[i]==ENT_FUSE){
                                        found=i;
                                        break;
                                }}
                                     if(found==-1)
                                     {
                                        return false;
                                     }
                                     
                                
                          for(int j=found;j<inventoryCount-1;j++)
                          {
                            inventory[j]=inventory[j+1];
                          }
                          inventoryCount--;
                          inventory[inventoryCount]=ENT_NONE;
                          objectives[OBJ_FUSE_INSTALLED]=true;
                            if (objectives[OBJ_LIFT_PASS]){
                                objectives[OBJ_LIFT2_ACTIVE] = true;
                                }
                          applyScoreDelta(score,SCORE_INSTALL_FUSE);
                          return true;

                             }
bool verifyCabinetCode(const char* enteredCode, const bool objectives[NUM_OBJECTIVES]){
                                      if(objectives[OBJ_CLUE_4]==false||objectives[OBJ_CLUE_2]==false || objectives[OBJ_CLUE_7]==false)
                                      {
                                        return false;
                                      }
                                      if(enteredCode[0]=='4'&& enteredCode[1]=='2'&&enteredCode[2]=='7'&&enteredCode[3]=='\0')
                                      {
                                        return true;
                                      }
                                   return false;
                             }

// Door lock mechanics, lifts, and cabinet verification without structures
