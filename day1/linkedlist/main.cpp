#include <iostream>
using namespace std;

class Node
{

public:
    Node *prev;
    Node *next;
    int data;

    Node(int data)
    {
        this->data = data;
        this->next = NULL;
        this->prev = NULL;
    }
};

class LinkedList
{
    Node *head;
    Node *tail;
    int index;

public:
    LinkedList()
    {
        head = tail = NULL;
        index = -1;
    }

    void add(int data)
    {

        Node *node = new Node(data);
        index = index + 1;

        if (head == NULL)
        {
            head = tail = node;
            node->next = NULL;
            node->prev = NULL;
        }
        else
        {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
    }
    void display()
    {
        Node *current = head;
        if (current == NULL)
        {
            cout << "Linked list Empty" << endl;
            return;
        }
        while (current != NULL)
        {
            // Display
            cout << current->data << "\t";
            // Jump
            current = current->next;
        }
        cout << endl;
    }
    bool searchNodeBydata(int data)
    {
        Node *node = getNodeUsingData(data);
        if (node == NULL)
        {
            return false;
        }
        else
        {
            return true;
        }
    }
    void removeNode(int data)
    {
        Node *node = getNodeUsingData(data);
        if (node == NULL)
        {
            cout << "Element Not found to delete" << endl;
            return;
        }
        index = index - 1;
        // Remove First
        if (node == head)
        {
            if (tail == node)
            {
                tail = head = NULL;
            }
            else
            {
                head = head->next;
                head->prev = NULL;
            }
        }
        // Remove Last
        else if (node == tail)
        {
            tail = node->prev;
            tail->next = NULL;
        }
        else
        { // Remove mid
            Node *C = node->next;
            Node *B = node->prev;
            C->prev = B;
            B->next = C;
        }
        delete node;
    }

    /// ===== 1- Insert After a given node =====
    void InsertAfter(int data, int afterData)
    {
        Node *target = getNodeUsingData(afterData);
        if (target == NULL)
        {
            cout << "Node with data " << afterData << " not found." << endl;
            return;
        }
        Node *node = new Node(data);
        index = index + 1;

        node->next = target->next;
        node->prev = target;

        if (target->next != NULL)
        {
            target->next->prev = node;
        }
        else
        {
            // inserting after the tail, so update tail
            tail = node;
        }
        target->next = node;
    }

    /// ===== 2- Insert Before a given node =====
    void InsertBefore(int data, int beforeData)
    {
        Node *target = getNodeUsingData(beforeData);
        if (target == NULL)
        {
            cout << "Node with data " << beforeData << " not found." << endl;
            return;
        }
        Node *node = new Node(data);
        index = index + 1;

        node->prev = target->prev;
        node->next = target;

        if (target->prev != NULL)
        {
            target->prev->next = node;
        }
        else
        {
            // inserting before the head, so update head
            head = node;
        }
        target->prev = node;
    }

    /// ===== 3- Get number of nodes =====
    int GetCount() { return index + 1; }

    /// ===== 4.a- Get Data By Index =====
    int GetDataByIndex(int idx)
    {
        if (idx < 0 || idx > index)
        {
            cout << "Index " << idx << " out of range." << endl;
            return -1;
        }
        Node *current = head;
        for (int i = 0; i < idx; i++)
        {
            current = current->next;
        }
        return current->data;
    }

    /// ===== 4.b- Overloading operator[] =====
    int operator[](int idx) { return GetDataByIndex(idx); }

    ~LinkedList()
    {
        Node *current = head;
        Node *currentold = NULL;
        while (current != NULL)
        {
            currentold = current;
            current = current->next;
            removeNode(currentold->data);
        }
        head = tail = NULL;
    }

private:
    Node *getNodeUsingData(int data)
    {
        Node *current = head;
        while (current != NULL)
        {
            if (current->data == data)
            {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }
};

int main()
{
    LinkedList mylist;
    mylist.add(10);
    mylist.add(20);
    mylist.add(30);
    mylist.add(40);

    cout << "Initial list: ";
    mylist.display();

    // 1- InsertAfter
    mylist.InsertAfter(25, 20);
    cout << "After InsertAfter(25, 20): ";
    mylist.display();

    // 2- InsertBefore
    mylist.InsertBefore(15, 20); 
    cout << "After InsertBefore(15, 20): ";
    mylist.display();

    // 3- GetCount
    cout << "Count: " << mylist.GetCount() << endl;

    // 4.a- GetDataByIndex
    cout << "mylist.GetDataByIndex(0) = " << mylist.GetDataByIndex(0) << endl;
    cout << "mylist.GetDataByIndex(1) = " << mylist.GetDataByIndex(1) << endl;
    cout << "mylist.GetDataByIndex(2) = " << mylist.GetDataByIndex(2) << endl;

    // 4.b- operator[]
    cout << "mylist[0] = " << mylist[0] << endl;
    cout << "mylist[1] = " << mylist[1] << endl;

    // Search
    cout << "Search 25: " << (mylist.searchNodeBydata(25) ? "Found" : "Not Found") << endl;
    cout << "Search 99: " << (mylist.searchNodeBydata(99) ? "Found" : "Not Found") << endl;

    // Remove
    mylist.removeNode(25);
    cout << "After removeNode(25): ";
    mylist.display();

    return 0;
}
