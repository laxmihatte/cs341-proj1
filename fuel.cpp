// UMBC - CMSC 341 - Spring 2026 - Proj1                                        
#include "fuel.h"

FuelSys::FuelSys(){
  m_current = nullptr;
}
FuelSys::~FuelSys(){
  if(m_current == nullptr){
    return;
  }
  // Start at the beginning
  Tank* saveTank = m_current->m_next;
  // End after the last
  m_current->m_next = nullptr;
  // Delete all pumps
  while(saveTank != nullptr){
    Pump* savePump = saveTank->m_pumps;
    while (savePump != nullptr){
      Pump* nextPump = savePump->m_next;
      delete savePump;
      savePump = nextPump;
    }
    // Delete all tanks
    Tank* nextTank = saveTank->m_next;
    delete saveTank;
    saveTank = nextTank;
  }
  m_current = nullptr;
}
bool FuelSys::addTank(int tankID, int tankCap, int tankFuel = 0) {
  // tankCap cannot be less than the min capacity
  if(tankCap < MINCAP){
    return false;
  }
  // The amount of fuel cannot exceed the tank capacity
  if(tankFuel > tankCap){
    return false;
  }
  // If the tankID is nonexistant
  if(tankID < 0){
    return false;
  }
  // Empty case
  // If there is no tank
  if(m_current == nullptr){
    // Create a new tank node
    Tank* newNode = new Tank(tankID, tankCap, tankFuel, nullptr, nullptr);
    // Point the node to itself b/c it's circular
    newNode->m_next = newNode;
    // Set the node to m_current and return true
    m_current = newNode;
    return true;
  }
  // Start at the front tank
  Tank* saveTank = m_current->m_next;
  // Loop till the last tank
  while(saveTank != m_current){
    // Found duplicate and return false
    if(saveTank->m_tankID == tankID){
      return false;
    }
    // Next node in list
    Tank* nextTank = saveTank->m_next;
    // Change position
    saveTank = nextTank;
  }
  // Check the last node
  if(m_current->m_tankID == tankID){
    return false;
  }

  // New tank to add
  Tank* insertNode = new Tank(tankID, tankCap, tankFuel, nullptr, nullptr);
  // Point the new tank infront after the current one/first
  insertNode->m_next = m_current->m_next;
  // First tank now points to new tank
  m_current->m_next = insertNode;
  // New tank comes after m_current
  m_current = insertNode;

  return true;
}

bool FuelSys::removeTank(int tankID){
  // Checks to see if the current node is there
  if(m_current == nullptr){
    return false;
  }

  // Front                                                                      
  Tank* front = m_current->m_next;
  // Lastest node                                                               
  Tank* last = m_current;
  // Node before last                                                           
  Tank* prev = m_current;

  // There is only one node if the front and last are the same
  if(front == last){
    // Check if the id matches
    if(front->m_tankID == tankID){
      Pump* savePump = front->m_pumps;
      // Delete pumps
      while (savePump != nullptr){
        Pump* nextPump = savePump->m_next;
        delete savePump;
        savePump = nextPump;
      }
      delete front;
      m_current = nullptr;
      return true;
    }
    return false;
  }
  // Loops thru. all tanks besides last
  while(front != last){
    // Once the tank is found, deletes its associated pumps
    if(front->m_tankID == tankID){
      Pump* savePump = front->m_pumps;
      while (savePump != nullptr){
        Pump* nextPump = savePump->m_next;
        delete savePump;
        savePump = nextPump;
      }
      // Relink last to the front's next
      last->m_next = front->m_next;
      // Delete the front
      delete front;
      return true;
    }else{
      // Make the lastest node the previous one
      prev = last;
      // Move the front so it can be deleted
      last = front;
      // Moves foward
      front = front->m_next;
    }
  }

  if(last->m_tankID == tankID){
    Pump* savePump = last->m_pumps;
    while (savePump != nullptr){
      Pump* nextPump = savePump->m_next;
      delete savePump;
      savePump = nextPump;
    }
    // Prev skips over last                                                   
    prev->m_next = last->m_next;
    // current becomes prev
    m_current = prev;
    // Delete the last node
    delete last;
    return true;
  }
  return false;
}

bool FuelSys::findTank(int tankID){
  if(m_current == nullptr){
    return false;
  }
  // front                                                                                                                                                    
  Tank* front = m_current->m_next;
  // current
  Tank* prev = m_current;

  while(front != m_current){
    if(front->m_tankID == tankID){
      // Sets the current to the node before the found tank
      // Found tank needs to be m_current->m_next
      m_current = prev;
      return true;
    }else{
      prev = front;
      front = front->m_next;
    }
  }
    if(m_current->m_tankID == tankID){
      m_current = prev;
      return true;
  }
  return false;
}

bool FuelSys::addPump(int tankID, int pumpID, int targetTank){
  if(m_current == nullptr){
    return false;
  } 
  // Looks for the source tank
  if(findTank(tankID) == false){
    return false;
  }
  // Since the findTank put m_current before the source tank
  // It is now pointing to m_next
  Tank* sourceTank = m_current->m_next;
  Tank* curr = m_current->m_next;
  Tank* foundTarget = nullptr;
  // Search for target tank
  while(curr != m_current){
    if(curr->m_tankID == targetTank){
      foundTarget = curr;
    } 
    curr = curr->m_next;
  }
  if(m_current->m_tankID == targetTank){
    foundTarget = m_current;
  } 
  if(foundTarget == nullptr){
    return false;
  }
  // Checks for duplicate pumpIDs
  Pump* multiplePump = sourceTank->m_pumps;
  while(multiplePump != nullptr){
      if(multiplePump->m_pumpID == pumpID){
        return false;
      } 
      multiplePump = multiplePump->m_next;
  }
  // Create a new pump
  // Then add it to the head of source tank's pump list
  Pump* newPump = new Pump(pumpID, targetTank, nullptr);
  newPump->m_next = sourceTank->m_pumps;
  sourceTank->m_pumps = newPump;
  return true;
}
bool FuelSys::removePump(int tankID, int pumpID){
  // No tanks
  if(m_current == nullptr){
    return false;
  }
  // Tank search
  // searchTank will be used later for pump travesal
  Tank* curr = m_current->m_next;
  Tank* sourceTank = nullptr;
  while(curr != m_current){
    if(curr->m_tankID == tankID){
      sourceTank = curr;
    }
    curr = curr->m_next;
  } 
  // Check m_current
  if(m_current->m_tankID == tankID){
    sourceTank = m_current; 
  } 
  
  // Not found
  if(sourceTank == nullptr){
    return false;
  }
  // prevPump is used to relink to the head when its time to delete
  // Same travesal pattern but w/ pumps
  Pump* prevPump = nullptr;
  Pump* currPump = sourceTank->m_pumps;
  while(currPump != nullptr){
    if(currPump->m_pumpID == pumpID){
      if(prevPump == nullptr){
        sourceTank->m_pumps = currPump->m_next;
      }else{
        prevPump->m_next = currPump->m_next;
      }
      delete currPump;
      return true;
    }
    prevPump = currPump;
    currPump = currPump->m_next;
  }
  return false;
 }
int FuelSys::totalFuel() const{
  // No tanks
  if(m_current == nullptr){
    return 0;
  }
  // Add up fuel from all tanks except m_current
  Tank* curr = m_current->m_next;
  int total = 0;
  while(curr != m_current){
   total += curr->m_tankFuel;
   curr = curr->m_next;
  }
  // Do m_current fuel
  if(m_current != nullptr){
   total += curr->m_tankFuel;
   curr = curr->m_next;
  }
  return total;
}
bool FuelSys::drain(int tankID, int pumpID, int fuel){
  // Search for the tank to drain from
  Tank* sourceTank = nullptr;
  Tank* curr = m_current->m_next;
  while(curr != m_current){
    if(curr->m_tankID == tankID){
     sourceTank = curr;
    }
    curr = curr->m_next;
  }
  if(m_current->m_tankID == tankID){
    sourceTank = m_current;
  }
  if(sourceTank == nullptr){
    return false;
  }

  // Search sourceTank's pump list for the correct pump
  Pump* targetPump = nullptr;
  Pump* curr1 = sourceTank->m_pumps;
  while(curr1 != nullptr){
    if(curr1->m_pumpID == pumpID){
      targetPump = curr1;
    }
    curr1 = curr1->m_next;
  }

  if(targetPump == nullptr){
    return false;
  }
  // Find the target tank
  Tank* targetTank = nullptr;
  Tank* curr2 = m_current->m_next;
  while(curr2 != m_current){
    if(curr2->m_tankID == targetPump->m_target){
     targetTank = curr2;
    }
    curr2 = curr2->m_next;
  }
  if(curr2->m_tankID == targetPump->m_target){
    targetTank = m_current;
  }

  if(targetTank == nullptr){
    return false;
  }

  // Difference 
  int difference = targetTank->m_tankCapacity - targetTank->m_tankFuel;
  if(fuel > sourceTank->m_tankFuel){
    // source doesn't have enough, transfer everything
    targetTank->m_tankFuel += sourceTank->m_tankFuel;
    sourceTank->m_tankFuel = 0;
  }else if(fuel > difference){
    // target doesn't have enough space, fill it to capacity
    sourceTank->m_tankFuel -= difference;
    targetTank->m_tankFuel = targetTank->m_tankCapacity;
  }else{
    // normal transfer
    sourceTank->m_tankFuel -= fuel;
    targetTank->m_tankFuel += fuel;
  }
  return true;
}
bool FuelSys::fill(int tankID, int fuel){
  // No tanks
  if(m_current == nullptr){
    return false;
  }
  // Negative feul
  if(fuel < 0){
    return false;
  }

  // Start at the front
  Tank* curr = m_current->m_next;
  while(curr != m_current){
    if(curr->m_tankID == tankID){
      // How much empty space is in the tank
      int difference = curr->m_tankCapacity - curr->m_tankFuel;
      // If the fuel is more than than the empty space avail.
      if(fuel > difference){
        // Fill it to the max
        curr->m_tankFuel = curr->m_tankCapacity;
        return true;
      }else{
        // Add normally otherwise
        curr->m_tankFuel += fuel;
        return true;
      }
    }
    curr = curr->m_next;
  }
  // Same logic for m_current
  if(m_current != nullptr){
   int difference = m_current->m_tankCapacity - m_current->m_tankFuel;
   if(fuel > difference){
     m_current->m_tankFuel = m_current->m_tankCapacity;
     return true;
   }else{
     m_current->m_tankFuel += fuel;
     return true;
    }
  }
   return false;
}
const FuelSys & FuelSys::operator=(const FuelSys & rhs){
  // self-assignment check
  if(this == &rhs){
    return *this;
  }
  // Delete travesal
  if(m_current != nullptr){
    Tank* saveTank = m_current->m_next;
    m_current->m_next = nullptr;
    while(saveTank != nullptr){
      // Delete all pumps
      Pump* savePump = saveTank->m_pumps;
      while(savePump != nullptr){
        Pump* nextPump = savePump->m_next;
        delete savePump;
        savePump = nextPump;
      }
      // Delete the tanks
      Tank* nextTank = saveTank->m_next;
      delete saveTank;
      saveTank = nextTank;
    }
    m_current = nullptr;
  }
  // Checks if rhs is empty
  if(rhs.m_current == nullptr){
      return *this;
  }
  // Front of rhs
  Tank* copyTank = rhs.m_current->m_next;
  while(copyTank != rhs.m_current){
    // Copy the tank
    addTank(copyTank->m_tankID, copyTank->m_tankCapacity, copyTank->m_tankFuel);
    Pump* copyPump = copyTank->m_pumps;
    // Previous pump 
    Pump* lastPump = nullptr;
    while(copyPump != nullptr){
      // Create a new pump
      Pump* newPump = new Pump(copyPump->m_pumpID, copyPump->m_target, nullptr);
      if(lastPump == nullptr){
        // First pump in the list
        m_current->m_pumps = newPump;
      }else{
        // Link it to the last 
        lastPump->m_next = newPump;
      }
      // Holds most recently added pump
      lastPump = newPump;
      copyPump = copyPump->m_next;
    }
    copyTank = copyTank->m_next;
  }
  // Do m_current
  // Copy the last tank
  addTank(rhs.m_current->m_tankID, rhs.m_current->m_tankCapacity, rhs.m_current->m_tankFuel);
  // Head
  Pump* copyPump2 = rhs.m_current->m_pumps;
  // Last copied pump
  Pump* lastPump2 = nullptr;
  while(copyPump2 != nullptr){
    // Create new pump
    Pump* newPump1 = new Pump(copyPump2->m_pumpID, copyPump2->m_target, nullptr);
    if(lastPump2 == nullptr){
      // First pump becomes head
      m_current->m_pumps = newPump1;
    }else{
      // Link to previous pump
      lastPump2->m_next = newPump1;
    }
    // Holds most recently added pump
    lastPump2 = newPump1;
    copyPump2 = copyPump2->m_next;
  }
  return *this;
}
void FuelSys::dumpSys() const{
    if (m_current != nullptr){
        Tank* tempTank = m_current->m_next;//we start at front item             
        //we continue visting nodes until we reach the cursor                   
        while(m_current != nullptr && tempTank != m_current){
            cout << "Tank " << tempTank->m_tankID << "(" << tempTank->m_tankFue\
l << " kg)" << endl;
            // now dump the targets for all pumps in this tank                  
            // we need to traverse the list of pumps                            
            dumpPumps(tempTank->m_pumps);
            tempTank = tempTank->m_next;
        }
        //at the end we visit the cursor (current)                              
        //this also covers the case that there is only one item                 
        cout << "Tank " << m_current->m_tankID << "(" << m_current->m_tankFuel \
<< " kg)" << endl;
        dumpPumps(tempTank->m_pumps);
        cout << "The current tank is " << m_current->m_tankID << endl;
    }
    else
        cout << "There is no tank in the system!\n\n";
}
void FuelSys::dumpPumps(Pump* pumps) const{
    // this traverses the linked list to the end                                
    Pump* tempPump = pumps;
    while (tempPump != nullptr){
        cout << " => pump " << tempPump->m_pumpID << "(To tank " << tempPump->m\
_target << ")" << endl;
        tempPump = tempPump->m_next;
    }
}



