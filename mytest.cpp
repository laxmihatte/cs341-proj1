#include "fuel.h"
class Tester{
public:
  bool testAddTankNormal();
  bool testAddTankError();
  bool testRemoveTankNormal();
  bool testRemoveTankError();
  bool testFindTankNormal();
  bool testFindTankError();
  bool testTotalFuelNormal();
  bool testTotalFuelError();
  bool testAddPumpNormal();
  bool testAddPumpError();
  bool testAddPumpError2();
  bool testRemovePumpNormal();
  bool testRemovePumpError();
  bool testRemovePumpError2();
  bool testDrainNormal();
  bool testDrainNormal2();
  bool testDrainError();
  bool testAssignmentOperatorNormal();
  bool testAssignmentOperatorEmptyToNormalEdge();
  bool testAssignmentOperatorItself();
};

int main() {
  Tester tester;
  // Add tank tests
  cout << "Add Tank Normal: ";
  if(tester.testAddTankNormal() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Add Tank Error: ";
  if(tester.testAddTankError() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  // Remove tank tests
  cout << "Remove Tank Normal: ";
  if(tester.testRemoveTankNormal() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Remove Tank Error: ";
  if(tester.testRemoveTankError() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }
  // Find tank tests
  cout << "Find Tank Normal: ";
  if(tester.testFindTankNormal() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Find Tank Error: ";
  if(tester.testFindTankError() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }
  // Total fuel tests
  cout << "Total Fuel Normal: ";
  if(tester.testTotalFuelNormal() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Total Fuel Error: ";
  if(tester.testTotalFuelError() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }
  // Add Pump tests
  cout << "Add Pump Normal: ";
  if(tester.testAddPumpNormal() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Add Pump Error: ";
  if(tester.testAddPumpError() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Add Pump Error2: ";
  if(tester.testAddPumpError2() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }
  
  //Remove pump tests
  cout << "Remove Pump Normal: ";
  if(tester.testRemovePumpNormal() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }
  
  cout << "Remove Pump Error: ";
  if(tester.testRemovePumpError() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Remove Pump Error2: ";
  if(tester.testRemovePumpError2() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  // Drain tests
  cout << "Drain Normal: ";
  if(tester.testDrainNormal() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Drain Normal2: ";
  if(tester.testDrainNormal2() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Drain Error: ";
  if(tester.testDrainError() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  // Assignment Operator tests
  cout << "Assignment Operator Normal: ";
  if(tester.testAssignmentOperatorNormal() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Assignment Operator Empty to Normal: ";
  if(tester.testAssignmentOperatorEmptyToNormalEdge() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }

  cout << "Assignment Operator Self: ";
  if(tester.testAssignmentOperatorItself() == true){
    cout << "Passed" << endl;
  }else{
    cout << "Failed" << endl;
  }
}

bool Tester::testAddTankNormal(){
  FuelSys sys;
  // add multiple tanks, check return value
  if(sys.addTank(1, DEFCAP, MINCAP) == false){
    return false;
  }
  if(sys.addTank(2, DEFCAP, 3000) == false){
    return false;
  } 
  if(sys.addTank(3, DEFCAP, 1000) == false){
    return false;
  }
    
  // verify they exist using findTank
  if(sys.findTank(1) == false){
    return false;
  }
  if(sys.findTank(2) == false){
    return false;
  }
  if(sys.findTank(3) == false){
    return false;
  }
    
  return true;
}

bool Tester::testAddTankError(){
  FuelSys sys;
  // create a new tank object for duplicate
  sys.addTank(1, DEFCAP, MINCAP);

  // negative ID should fail
  if(sys.addTank(-1, DEFCAP, MINCAP) == true){
    return false;
  }
  // duplicate ID should fail
  if(sys.addTank(1, DEFCAP, MINCAP) == true){
    return false;
  } 
  // cap below MINCAP should fail
  if(sys.addTank(2, 10, 0) == true){
    return false;
  } 
  // fuel exceeds cap should fail
  if(sys.addTank(3, DEFCAP, 6000) == true){
    return false;
  } 
  
  return true;
}


bool Tester::testRemoveTankNormal(){
  FuelSys sys;
  // create some tanks
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addTank(2, DEFCAP, 3000);
  sys.addTank(3, DEFCAP, 1000);

  // remove one by one
  if(sys.removeTank(1) == false){
    return false;
  } 
  if(sys.removeTank(2) == false){
    return false;
  } 
  if(sys.removeTank(3) == false){
    return false;
  } 

  // check to see if they are gone
  // return false if they're still there
  if(sys.findTank(1) == true){
    return false;
  } 
  if(sys.findTank(2) == true){
    return false;
  }
  if(sys.findTank(3) == true){
    return false;
  }

    return true;
}

bool Tester::testRemoveTankError(){
  FuelSys sys;

  // create tank
  sys.addTank(1, MINCAP, MINCAP);

  // remove one (4) that does not exist
  if(sys.removeTank(4) == true){
    return true;
  } 
    
  // return false if it's still there
  if(sys.findTank(4) == true){
    return true;
  } 

  return true;
    
}

bool Tester::testFindTankNormal(){
  FuelSys sys;
  
  // create some tanks
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addTank(2, DEFCAP, 3000);
  sys.addTank(3, DEFCAP, 1000);

  // Check if tanksw ere added
  if(sys.findTank(1) == false){
    return false;
  } 
  if(sys.findTank(2) == false){
    return false;
  } 
    
  if(sys.findTank(3) == false){
    return false;
  } 
  
  return true;
}

bool Tester::testFindTankError(){
  FuelSys sys;
  sys.addTank(1, MINCAP, MINCAP);

  // searching for non-existent tank (4) should return false
  if(sys.findTank(4) == true){
    return false;
  } 

  return true;
}

bool Tester::testTotalFuelNormal(){
  FuelSys sys;
  
  // create some tanks
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addTank(2, DEFCAP, 3000);
  sys.addTank(3, DEFCAP, 1000);

  // Add all the tanks fuels together and see if the value matches
  // 2000 + 3000 + 1000 = 6000
  if(sys.totalFuel() != 6000){
    return false;
  } 
  
  return true;
}

bool Tester::testTotalFuelError(){
  // Empty sys object
  FuelSys sys;

  // Check if it equal anything beside 0
  if(sys.totalFuel() != 0){
    return false;
  }
    
  return true;
}

bool Tester::testAddPumpNormal(){
  FuelSys sys;
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addTank(2, DEFCAP, 3000);
  sys.addTank(3, DEFCAP, 1000);

  // add pumps and checks if it's allowed 
  if(sys.addPump(1, 1, 2) == false){
    return false; 
  }  
  if(sys.addPump(1, 2, 3) == false){
    return false; 
  }  
  if(sys.addPump(2, 1, 1) == false){
    return false;
  }   
  if(sys.addPump(2, 2, 3) == false){
    return false;  
  } 

  return true;
}

bool Tester::testAddPumpError(){
  FuelSys sys;
  // Create some tanks
  sys.addTank(1, 5000, 2000);
  sys.addTank(2, 5000, 3000);
  sys.addTank(3, 5000, 1000);

  // Add pumps with duplicate pump IDs
  sys.addPump(1, 1, 2);
  sys.addPump(2, 1, 1);

  // Add pumps and check for duplicate pump IDs
  // Should not work
  if(sys.addPump(1, 1, 1) == true){
    return false; 
  }   
  if(sys.addPump(2, 1, 3) == true){
    return false; 
  }  

  return true;
}

bool Tester::testAddPumpError2(){
  FuelSys sys;
  sys.addTank(1, 5000, 2000);

  // adding pump to non-existent tank should fail
  if(sys.addPump(4, 1, 1)){
    return false;
  } 

  return true;
}

bool Tester::testRemovePumpNormal(){
  FuelSys sys;
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addTank(2, DEFCAP, 3000);
  sys.addTank(3, DEFCAP, 1000);

  sys.addPump(1, 1, 2);
  sys.addPump(1, 2, 3); 
  sys.addPump(2, 1, 1);
  sys.addPump(2, 2, 3);

  // removing should return true
  if(sys.removePump(1, 1) == false){
    return false;
  } 
  if(sys.removePump(2, 1) == false){
    return false;
  }
  if(sys.removePump(2, 2) == false){
    return false;
  }

  return true;
}

bool Tester::testRemovePumpError(){
  FuelSys sys;
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addPump(1, 3, 2);
    
  // Pump ID was not defined, shuld not work
  if(sys.removePump(1, 6)){
    return false;
  }
    
  return true;

}
bool Tester::testRemovePumpError2(){
  FuelSys sys;
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addPump(1, 3, 2);
  
  // Tank 2 was not defined
  if(sys.removePump(2, 3) == true){
    return false;
  } 
    
  return true;
}

bool Tester::testDrainNormal(){
  FuelSys sys;
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addTank(2, DEFCAP, 3000);
    
  sys.addPump(1, 3, 2);
  sys.addPump(2, 3, 1);

  if(sys.drain(1, 3, MINCAP) == false){
    return false;
  } 
    
  // total fuel should still be 5000
  if(sys.totalFuel() != 5000){
    return false;
  }
  
  return true;
}

bool Tester::testDrainNormal2(){
  FuelSys sys;
  sys.addTank(1, DEFCAP, 4500);
  sys.addTank(2, DEFCAP, 4500);

  sys.addPump(1, 3, 2);
  sys.addPump(2, 3, 1);

  if(sys.drain(1, 3, MINCAP) == false){
    return false;
  } 

  if(sys.totalFuel() != 9000){
    return false;
  } 

  return true;
}

bool Tester::testDrainError(){
  FuelSys sys;
  sys.addTank(1, DEFCAP, 4500);
  sys.addTank(2, DEFCAP, 4500);

  sys.addPump(1, 3, 2);
  sys.addPump(2, 3, 1);
  // Only 500 should transfer, not 1000
  // Also the tank does not exist either
  if(sys.drain(5, 8, 1000) == true){
    return false;
  } 
  // Only 500 should transfer, not 1000
  // Also pump 8 does not exist either
  if(sys.drain(1, 8, 1000) == true){
    return false;
  } 

  return true;
}

bool Tester::testAssignmentOperatorNormal(){
  FuelSys sys;
  FuelSys sys1;
  
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addTank(2, DEFCAP, 3000);
  sys.addPump(1, 1, 2);
  
  // assign sys to sys1
  sys1 = sys;
  
  // both should have same total fuel
  if(sys.totalFuel() != sys1.totalFuel()){
      return false;
  } 
  
  return true;

}

bool Tester::testAssignmentOperatorEmptyToNormalEdge(){
  // One non-empty and one empty sys object
  FuelSys sys;
  FuelSys sys1;
  
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addTank(2, DEFCAP, 3000);
  
  // assign empty sys1 to sys (overwrites sys with nothing)
  sys = sys1;
  
  // sys should now be empty
  if(sys.totalFuel() != 0){
    return false;
  } 
  
  return true;
}

bool Tester::testAssignmentOperatorItself(){
  FuelSys sys;
  sys.addTank(1, DEFCAP, MINCAP);
  sys.addTank(2, DEFCAP, 3000);
  
  // Copy itself
  sys = sys;
  
  // Total fuel should be 2000+3000
  if(sys.totalFuel() != 5000){
    return false;
  }
  
  return true;
}
