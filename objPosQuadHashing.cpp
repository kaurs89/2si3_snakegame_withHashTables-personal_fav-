#include "objPosQuadHashing.h"

#include <iostream>
using namespace std;

objPosQuadHashing::objPosQuadHashing()
{
    // do you need anything here?     
}

objPosQuadHashing::objPosQuadHashing(int size) : objPosHashTable(size)
{
    // do you need to modify anything here?
}

objPosQuadHashing::~objPosQuadHashing()
{
    // do you need anything here?     
}

bool objPosQuadHashing::insert(const objPos &thisPos)
{
    // Insert thisPos into the Hash Table (if not already inserted) using Quadratic Probing

    // Insert thisPos into the Hash Table (if not already inserted) using Linear Probing
    char pf = thisPos.getPF();
    int num = thisPos.getNum();
    int hashi = calculateHashing(pf, num);
    int hashies = hashi;
    int probes = 1;

    //cout << "Inserting: " << thisPos.getPF() << thisPos.getNum() << endl;

    while(probes < TABLE_SIZE)
    {
        if(myHashTable[hashies].getSym() == 0)
        {
            myHashTable[hashies] = thisPos;
            myHashTable[hashies].setSym('v');
            return true;
        }

        hashies = (hashi + (probes)*probes) % TABLE_SIZE;
        probes++;
    }

    if(probes >= MAX_PROBING_COUNT)
    {
        return false;
    }


    // When inserting, using Symbol as a way to check if the table entry is occupied or free
    //    Symbol = 0 (FREE),   Symbol = 'v' (Occupied)
}

bool objPosQuadHashing::remove(const objPos &thisPos)  // lazy delete 
{
    // Remove thisPos from the Hash Table using Quadratic Probing

    //cout << "Removing: " << thisPos.getPF() << thisPos.getNum() << endl;
    char pf = thisPos.getPF();
    int num = thisPos.getNum();
    int hashi = calculateHashing(pf, num);
    int hashies = hashi;
    int probes = 1;
    
    while(probes < TABLE_SIZE)
    {
        if(myHashTable[hashies].getNum() == num && myHashTable[hashies].getPF() == pf && myHashTable[hashies].getSym() == 'v')
        {
            myHashTable[hashies].setSym(0);
            cout << "Symbol: " << thisPos.getSym() << endl;
            return true;
        }

        hashies = (hashi + (probes)^2) % TABLE_SIZE;
        probes++;
    }

    if(probes >= MAX_PROBING_COUNT)
    {
        return false;
    }
    // If found in the table, apply lazy deletion by setting Symbol = 0 (free), and return true
    // If not found in the table, return false

    // You need to think carefully about what conditions will end the probing
    // During debugging, you may use MAX_PROBING_COUNT defined in objPosHash.h as a hard limit to the number of probes 
    // to be carried out.  This hard limit is not to fix the bug, but only to help you debugger more easily.
}

bool objPosQuadHashing::isInTable(const objPos &thisPos) const
{
    // Check if thisPos is in the Hash Table using Quadratic Probing

    int num = thisPos.getNum();
    char pf = thisPos.getPF();
    int hashind = calculateHashing(pf, num);
    int hashinds = hashind;
    int probes = 1;
    

    while(probes < TABLE_SIZE)
    {
        if(myHashTable[hashinds].getNum() == num && myHashTable[hashinds].getPF() == pf && myHashTable[hashinds].getSym() == 'v')
        {
            return true; 
        }

        hashinds = (hashind + (probes)^2) % TABLE_SIZE;
        probes++;

        if(probes >= MAX_PROBING_COUNT)
        {
            return false;
        }
    }

    return false;

    // If found in the table, return true
        // Remember, finding the match is not enough.  The entry has to be VALID (symbol = 'v').
    // If not found in the table, return false

    // You need to think carefully about what conditions will end the probing
    // During debugging, you may use MAX_PROBING_COUNT defined in objPosHash.h as a hard limit to the number of probes 
    // to be carried out.  This hard limit is not to fix the bug, but only to help you debugger more easily. 
}