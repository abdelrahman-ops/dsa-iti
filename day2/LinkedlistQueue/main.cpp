#include <iostream>
using namespace std;

class Node
{

public:
    Node *next;
    int data;

    Node(int data)
    {
        this->data = data;
        this->next = NULL;
    }
};

class Queue
{
    Node *frontPtr;
    Node *rearPtr;

public:
    Queue()
    {
        frontPtr = NULL;
        rearPtr = NULL;
    }

    /// deep copy constructor
    Queue(const Queue &q)
    {
        frontPtr = NULL;
        rearPtr = NULL;

        Node *current = q.frontPtr;
        while (current != NULL)
        {
            enqueue(current->data);
            current = current->next;
        }
    }

    /// deep copy assignment operator
    Queue &operator=(const Queue &q)
    {
        if (this == &q)
            return *this;

        clear();

        Node *current = q.frontPtr;
        while (current != NULL)
        {
            enqueue(current->data);
            current = current->next;
        }
        return *this;
    }

    void enqueue(int value)
    {
        Node *node = new Node(value);
        if (empty())
        {
            frontPtr = node;
            rearPtr = node;
        }
        else
        {
            rearPtr->next = node;
            rearPtr = node;
        }
    }

    void dequeue()
    {
        if (empty())
        {
            throw "Queue is empty, cannot dequeue.";
        }
        Node *temp = frontPtr;
        frontPtr = frontPtr->next;

        /// handle removing the final node so rearPtr doesn't dangle
        if (frontPtr == NULL)
        {
            rearPtr = NULL;
        }

        delete temp;
    }

    int front()
    {
        if (empty())
        {
            throw "Queue is empty, no front element.";
        }
        return frontPtr->data;
    }

    int back()
    {
        if (empty())
        {
            throw "Queue is empty, no back element.";
        }
        return rearPtr->data;
    }

    bool empty()
    {
        return frontPtr == NULL;
    }

    int size()
    {
        int n = 0;
        Node *current = frontPtr;
        while (current != NULL)
        {
            n++;
            current = current->next;
        }
        return n;
    }

    void clear()
    {
        Node *current = frontPtr;
        while (current != NULL)
        {
            Node *temp = current;
            current = current->next;
            delete temp;
        }
        frontPtr = NULL;
        rearPtr = NULL;
    }

    void display()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
            return;
        }
        cout << "Front -> ";
        Node *current = frontPtr;
        while (current != NULL)
        {
            cout << current->data << "\t";
            current = current->next;
        }
        cout << "<- Back" << endl;
    }

    ~Queue()
    {
        clear();
    }
};

int main()
{
    Queue q;

    cout << "Initial empty: " << (q.empty() ? "true" : "false")
         << ", size: " << q.size() << endl;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.enqueue(40);
    cout << endl << "After enqueue 10, 20, 30, 40:" << endl;
    q.display();
    cout << "Front: " << q.front() << ", Back: " << q.back()
         << ", Size: " << q.size() << endl;

    q.dequeue();
    q.dequeue();
    cout << endl << "After 2 dequeues:" << endl;
    q.display();
    cout << "Front: " << q.front() << ", Back: " << q.back()
         << ", Size: " << q.size() << endl;

    // test deep copy constructor
    Queue q2 = q;
    cout << endl << "q2 (copied from q):" << endl;
    q2.display();

    q2.enqueue(99);
    cout << "q2 after enqueue(99):" << endl;
    q2.display();
    cout << "q (original, unchanged):" << endl;
    q.display();

    // test removing down to final node and reusing
    q.dequeue();
    q.dequeue();
    cout << endl << "After dequeuing remaining nodes (final node handled):" << endl;
    q.display();
    cout << "Empty: " << (q.empty() ? "true" : "false") << ", Size: " << q.size() << endl;

    // test try-catch on empty queue
    try
    {
        q.dequeue();
    }
    catch (const char *msg)
    {
        cout << "Caught: " << msg << endl;
    }

    try
    {
        q.front();
    }
    catch (const char *msg)
    {
        cout << "Caught: " << msg << endl;
    }

    // verify reuse after emptying + deep copy assignment
    q.enqueue(500);
    q2 = q;
    q2.enqueue(600);
    cout << endl << "After reuse + q2 = q + q2.enqueue(600):" << endl;
    cout << "q : ";
    q.display();
    cout << "q2: ";
    q2.display();

    // test clear
    q2.clear();
    cout << endl << "q2 after clear:" << endl;
    q2.display();

    return 0;
}
