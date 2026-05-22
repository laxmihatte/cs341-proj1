// UMBC - CMSC 341 - Spring 2026 - Proj1
#ifndef FUEL_H
#define FUEL_H
#include <iostream>
using namespace std;
// default values
const int MINCAP = 2000; // Minimum Capacity in Kg
const int DEFCAP = 5000; // Default capacity in Kg
class Grader;//this class is for grading purposes, no need to do anything
class Tester;//this is your tester class, you add your test functions in this class
class Pump;  //forward declaration
class FuelSys;//forward declaration
class Tank{
    public:
    friend class Tester;
    friend class Grader;
    friend class FuelSys;
    Tank();
    Tank(int ID, int tankCap, int tankFuel = 0, 
        Pump* pumpList = nullptr, Tank* nextTank = nullptr)
    {
        m_tankID = ID; m_tankCapacity = tankCap; m_tankFuel = tankFuel;
        m_pumps = pumpList; m_next = nextTank;
    }
    private:
    int m_tankID;       // unique identifier
    int m_tankCapacity;
    int m_tankFuel;     // current amount of fuel in the tank
    Pump * m_pumps;
    Tank * m_next;
};
class Pump{
    public:
    friend class Tester;
    friend class Grader;
    friend class FuelSys;
    Pump();
    Pump(int ID, int target, Pump* nextPump = nullptr){
        m_pumpID = ID; m_target = target;
        m_next = nextPump;
    }
    private:
    int m_pumpID;   // unique identifier
    int m_target;   // ID of the target tank for transfer
    Pump * m_next;
};
class FuelSys{
    public:
    friend class Tester;
    friend class Grader;
    // Precond.: none
    // Postcond.: m_current = nullptr
    // Desc: Creates empty fuel system
    FuelSys();
    // Precond.: none
    // Postcond.: all tanks/pumps deleted
    // Desc: deallocates all memory and reinitializes member variables
    ~FuelSys();
    // Precond.: none
    // Postcond.: deep copy of rhs
    // Desc: the current object has the same information as rhs object
    const FuelSys & operator=(const FuelSys & rhs);
    // Precond.: tankID >= 0, capacity >= MINCAP, tankFuel <= capacity, no duplicate ID
    // Postcond.: new tank object inserted, becomes m_current
    // Desc: new tank is added
    bool addTank(int tankID, int capacity, int tankFuel);
    // Precond.: tank exists
    // Postcond.: tank and its pumps deleted, list relinked
    // Desc: removes tank from list
    bool removeTank(int tankID);
    // Precond.: atleast one tank exists
    // Postcond.: if tank is found, it becomes the next of current
    // Desc: searches for tank, makes it next of current
    bool findTank(int tankID); 
    // Precond.: both tanks exist, no duplicate pumpID on source tank
    // Postcond.: new pump added to head of source tank's pump list
    // Desc: removes pump from tank
    bool addPump(int tankID, int pumpID, int targetTank);
    // Precond.: tank exists, pump exists on that tank
    // Postcond.: pump deleted, list relinked
    // Desc: removes pump from tank
    bool removePump(int tankID, int pumpID);
    // Precond.: tank exists, fuel >= 0
    // Postcond.: tank fuel increased
    // Desc: fill the tank with fuel
    bool fill(int tankID, int fuel);    
    // Precond.: source tank exists, pump exists, target tank exists
    // Postcond.: fuel transferred from source to target
    // Desc: transfers fuel through a pump
    bool drain(int tankID, int pumpID, int fuel);
    // Precond.: none
    // Postcond.: none
    // Desc: return the total fuel of airplane
    int totalFuel() const;  
    // the dump function is provided to facilitate debugging
    // using dump function for test cases is not accepted
    void dumpSys() const;
    void dumpPumps(Pump* pumps) const;
    private:
    Tank * m_current;

    // ***************************************************
    // Any private helper functions must be delared here!
    // ***************************************************

};
#endif