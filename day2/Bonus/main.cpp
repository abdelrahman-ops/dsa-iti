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

class Stack
{
    Node *head;

public:
    Stack()
    {
        head = NULL;
    }

    Stack(const Stack &s)
    {
        head = NULL;
        if (s.head == NULL)
            return;

        int n = 0;
        Node *current = s.head;
        while (current != NULL)
        {
            n++;
            current = current->next;
        }

        int *temp = new int[n];
        current = s.head;
        for (int i = 0; i < n; i++)
        {
            temp[i] = current->data;
            current = current->next;
        }

        for (int i = n - 1; i >= 0; i--)
        {
            push(temp[i]);
        }
        delete[] temp;
    }

    Stack &operator=(const Stack &s)
    {
        if (this == &s)
            return *this;
        clear();
        if (s.head == NULL)
            return *this;

        int n = 0;
        Node *current = s.head;
        while (current != NULL)
        {
            n++;
            current = current->next;
        }

        int *temp = new int[n];
        current = s.head;
        for (int i = 0; i < n; i++)
        {
            temp[i] = current->data;
            current = current->next;
        }

        for (int i = n - 1; i >= 0; i--)
        {
            push(temp[i]);
        }
        delete[] temp;
        return *this;
    }

    void push(int data)
    {
        Node *node = new Node(data);
        node->next = head;
        head = node;
    }

    int pop()
    {
        if (head == NULL)
        {
            throw "Stack is empty, cannot pop.";
        }
        Node *temp = head;
        int val = temp->data;
        head = head->next;
        delete temp;
        return val;
    }

    int peek()
    {
        if (head == NULL)
        {
            throw "Stack is empty, cannot peek.";
        }
        return head->data;
    }

    bool isEmpty()
    {
        return head == NULL;
    }

    int size()
    {
        int n = 0;
        Node *current = head;
        while (current != NULL)
        {
            n++;
            current = current->next;
        }
        return n;
    }

    void clear()
    {
        Node *current = head;
        while (current != NULL)
        {
            Node *temp = current;
            current = current->next;
            delete temp;
        }
        head = NULL;
    }

    ~Stack()
    {
        clear();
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
            cout << "Empty" << endl;
            return;
        }
        Node *current = frontPtr;
        while (current != NULL)
        {
            cout << current->data << "\t";
            current = current->next;
        }
        cout << endl;
    }

    ~Queue()
    {
        clear();
    }
};


class QueueUsingStacks
{
    Stack inStack;
    Stack outStack;


    void transferIfNeeded()
    {
        if (outStack.isEmpty())
        {
            while (!inStack.isEmpty())
            {
                outStack.push(inStack.pop());
            }
        }
    }

public:
    void enqueue(int value)
    {
        inStack.push(value);
    }

    void dequeue()
    {
        if (empty())
        {
            throw "Queue is empty, cannot dequeue.";
        }
        transferIfNeeded();
        outStack.pop();
    }

    int front()
    {
        if (empty())
        {
            throw "Queue is empty, no front element.";
        }
        transferIfNeeded();
        return outStack.peek();
    }

    int back()
    {
        if (empty())
        {
            throw "Queue is empty, no back element.";
        }
        if (!inStack.isEmpty())
        {
            return inStack.peek();
        }
        
        while (!outStack.isEmpty())
        {
            inStack.push(outStack.pop());
        }
        int backVal = inStack.peek();
        while (!inStack.isEmpty())
        {
            outStack.push(inStack.pop());
        }
        return backVal;
    }

    bool empty()
    {
        return inStack.isEmpty() && outStack.isEmpty();
    }

    int size()
    {
        return inStack.size() + outStack.size();
    }

    void clear()
    {
        inStack.clear();
        outStack.clear();
    }

    void display()
    {
        if (empty())
        {
            cout << "Queue is empty" << endl;
            return;
        }

        Stack outCopy = outStack;
        Stack inCopy = inStack;
        Stack temp;

        cout << "Front -> ";
        while (!outCopy.isEmpty())
        {
            cout << outCopy.pop() << "\t";
        }
        while (!inCopy.isEmpty())
        {
            temp.push(inCopy.pop());
        }
        while (!temp.isEmpty())
        {
            cout << temp.pop() << "\t";
        }
        cout << "<- Back" << endl;
    }
};


class StackUsingQueues
{
    Queue q1;
    Queue q2;

public:
    void push(int value)
    {
       
        q2.enqueue(value);
        while (!q1.empty())
        {
            q2.enqueue(q1.front());
            q1.dequeue();
        }
        
        while (!q2.empty())
        {
            q1.enqueue(q2.front());
            q2.dequeue();
        }
    }

    int pop()
    {
        if (isEmpty())
        {
            throw "Stack is empty, cannot pop.";
        }
        int val = q1.front();
        q1.dequeue();
        return val;
    }

    int peek()
    {
        if (isEmpty())
        {
            throw "Stack is empty, cannot peek.";
        }
        return q1.front();
    }

    bool isEmpty()
    {
        return q1.empty();
    }

    int size()
    {
        return q1.size();
    }

    void clear()
    {
        q1.clear();
        q2.clear();
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "Stack is empty" << endl;
            return;
        }
        cout << "Top -> ";
        q1.display();
    }
};

int main()
{
    cout << "===== 1. Queue Using Two Stacks =====" << endl;
    QueueUsingStacks q;
    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    q.display();
    cout << "Front: " << q.front() << ", Back: " << q.back()
         << ", Size: " << q.size() << endl;

    q.dequeue();
    cout << "After dequeue:" << endl;
    q.display();


    q.enqueue(40);
    q.enqueue(50);
    cout << "After enqueue 40, 50:" << endl;
    q.display();
    cout << "Front: " << q.front() << ", Back: " << q.back()
         << ", Size: " << q.size() << endl;

    while (!q.empty())
    {
        cout << "Dequeue front (" << q.front() << ")" << endl;
        q.dequeue();
    }

    try
    {
        q.dequeue();
    }
    catch (const char *msg)
    {
        cout << "Caught: " << msg << endl;
    }

    cout << endl << "===== 2. Stack Using Two Queues =====" << endl;
    StackUsingQueues s;
    s.push(10);
    s.push(20);
    s.push(30);
    s.push(40);
    s.display();
    cout << "Peek: " << s.peek() << ", Size: " << s.size() << endl;

    cout << "Popped: " << s.pop() << endl;
    s.display();

    cout << "Popped: " << s.pop() << endl;
    s.display();

    StackUsingQueues s2 = s;
    s2.push(99);
    cout << "s2 (copied + push 99): ";
    s2.display();
    cout << "s  (original): ";
    s.display();

    s.clear();
    try
    {
        s.pop();
    }
    catch (const char *msg)
    {
        cout << "Caught: " << msg << endl;
    }

    return 0;
}
