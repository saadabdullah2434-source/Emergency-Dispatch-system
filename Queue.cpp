#include "Queue.h"

Queue::Queue()
{
    front = NULL;
    rear = NULL;
    count = 0;
}

Queue::~Queue()
{
    Patient temp;
    while (dequeue(temp))
    {
    }
}

void Queue::enqueue(Patient p)
{
    QNode* newNode = new QNode;
    newNode->data = p;
    newNode->next = NULL;

    if (rear == NULL)
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
    count++;
}

bool Queue::dequeue(Patient& p)
{
    if (front == NULL)
        return false;

    QNode* temp = front;
    p = temp->data;
    front = front->next;
    if (front == NULL)
        rear = NULL;
    delete temp;
    count--;
    return true;
}

bool Queue::isEmpty()
{
    return front == NULL;
}

int Queue::size()
{
    return count;
}

void Queue::display()
{
    if (front == NULL)
    {
        cout << "  No patients waiting." << endl;
        return;
    }
    int position = 1;
    QNode* cur = front;
    while (cur != NULL)
    {
        cout << "  " << position << ". ID " << cur->data.id << "  "
             << cur->data.name << "  (age " << cur->data.age << ")" << endl;
        cur = cur->next;
        position++;
    }
}

void Queue::saveTo(ofstream& out)
{
    QNode* cur = front;
    while (cur != NULL)
    {
        writePatient(out, cur->data);
        cur = cur->next;
    }
}

bool Queue::peek(Patient& p)
{
    if (front == NULL)
        return false;
    p = front->data;
    return true;
}

int Queue::fill(Patient arr[], int maxCount)
{
    int n = 0;
    QNode* cur = front;
    while (cur != NULL && n < maxCount)
    {
        arr[n] = cur->data;
        n++;
        cur = cur->next;
    }
    return n;
}
