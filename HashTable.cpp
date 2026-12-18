#include "HashTable.h"

HashTable::HashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
        table[i] = NULL;
    count = 0;
}

HashTable::~HashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* cur = table[i];
        while (cur != NULL)
        {
            HashNode* temp = cur;
            cur = cur->next;
            delete temp;
        }
    }
}

int HashTable::hashFunction(int id)
{
    return id % TABLE_SIZE;
}

void HashTable::insert(Patient p)
{
    int index = hashFunction(p.id);

    // if the ID already exists, just update it
    HashNode* cur = table[index];
    while (cur != NULL)
    {
        if (cur->data.id == p.id)
        {
            cur->data = p;
            return;
        }
        cur = cur->next;
    }

    HashNode* newNode = new HashNode;
    newNode->data = p;
    newNode->next = table[index];
    table[index] = newNode;
    count++;
}

Patient* HashTable::find(int id)
{
    HashNode* cur = table[hashFunction(id)];
    while (cur != NULL)
    {
        if (cur->data.id == id)
            return &cur->data;
        cur = cur->next;
    }
    return NULL;
}

int HashTable::size()
{
    return count;
}

// saves every patient who is NOT waiting (waiting ones are saved by the Queue)
void HashTable::saveTo(ofstream& out)
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* cur = table[i];
        while (cur != NULL)
        {
            if (cur->data.status != WAITING)
                writePatient(out, cur->data);
            cur = cur->next;
        }
    }
}

int HashTable::countByStatus(int status)
{
    int total = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* cur = table[i];
        while (cur != NULL)
        {
            if (cur->data.status == status)
                total++;
            cur = cur->next;
        }
    }
    return total;
}
