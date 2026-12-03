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

    Node *getMiddle(Node *start, Node *end)
    {
        if (start == NULL)
            return NULL;

        Node *slow = start;
        Node *fast = start->next;

        while (fast != end)
        {
            fast = fast->next;
            if (fast != end)
            {
                slow = slow->next;
                fast = fast->next;
            }
        }
        return slow;
    }

public:
    LinkedList()
    {
        head = tail = NULL;
    }

    void add(int data)
    {
        Node *node = new Node(data);
        if (head == NULL)
        {
            head = tail = node;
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
        if (head == NULL)
        {
            cout << "Linked list Empty" << endl;
            return;
        }
        Node *current = head;
        while (current != NULL)
        {
            cout << current->data << "\t";
            current = current->next;
        }
        cout << endl;
    }

    Node *binarySearch(int target)
    {
        Node *start = head;
        Node *end = NULL;

        do
        {
            Node *mid = getMiddle(start, end);
            if (mid == NULL)
                return NULL;

            if (mid->data == target)
                return mid;
            else if (mid->data < target)
                start = mid->next;
            else
                end = mid;
        } while (end == NULL || end != start);

        return NULL;
    }

    ~LinkedList()
    {
        Node *current = head;
        while (current != NULL)
        {
            Node *temp = current;
            current = current->next;
            delete temp;
        }
        head = tail = NULL;
    }
};

void printSearchResult(LinkedList &list, int target)
{
    Node *result = list.binarySearch(target);
    cout << "Search " << target << ": ";
    if (result != NULL)
        cout << "Found (" << result->data << ")" << endl;
    else
        cout << "Not Found" << endl;
}

int main()
{
    LinkedList list;
    list.add(10);
    list.add(20);
    list.add(30);
    list.add(40);
    list.add(50);
    list.add(60);
    list.add(70);

    cout << "Sorted List: ";
    list.display();
    cout << endl;

    printSearchResult(list, 10);
    printSearchResult(list, 40);
    printSearchResult(list, 70);
    printSearchResult(list, 20);
    printSearchResult(list, 60);

    printSearchResult(list, 5);
    printSearchResult(list, 35);
    printSearchResult(list, 99);
    
    LinkedList single;
    single.add(42);
    cout << endl << "Single element [42]:" << endl;
    printSearchResult(single, 42);
    printSearchResult(single, 10);
    printSearchResult(single, 99);

    LinkedList emptyList;
    cout << endl << "Empty list:" << endl;
    printSearchResult(emptyList, 10);

    return 0;
}
