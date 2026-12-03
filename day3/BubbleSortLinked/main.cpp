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

    // Swaps two adjacent nodes a and b (where a->next == b) by relinking pointers
    void swapAdjacent(Node *a, Node *b)
    {
        Node *before = a->prev;
        Node *after = b->next;

        b->prev = before;
        b->next = a;
        a->prev = b;
        a->next = after;

        if (before != NULL)
            before->next = b;
        else
            head = b;

        if (after != NULL)
            after->prev = a;
        else
            tail = a;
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

    void displayReverse()
    {
        if (tail == NULL)
        {
            cout << "Linked list Empty" << endl;
            return;
        }
        Node *current = tail;
        while (current != NULL)
        {
            cout << current->data << "\t";
            current = current->prev;
        }
        cout << endl;
    }

    void bubbleSort()
    {
        if (head == NULL || head->next == NULL)
            return;

        bool swapped;
        Node *end = NULL; // right boundary of unsorted region

        do
        {
            swapped = false;
            Node *current = head;

            while (current->next != end)
            {
                if (current->data > current->next->data)
                {
                    swapAdjacent(current, current->next);
                    swapped = true;
                    // current is now shifted one step forward after the swap
                }
                else
                {
                    current = current->next;
                }
            }
            end = current;
        } while (swapped);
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

int main()
{
    LinkedList list1;
    list1.add(40);
    list1.add(10);
    list1.add(30);
    list1.add(20);
    list1.add(50);
    list1.add(10);

    cout << "Before Bubble Sort: ";
    list1.display();

    list1.bubbleSort();

    cout << "After Bubble Sort : ";
    list1.display();

    cout << "Reverse (via prev): ";
    list1.displayReverse();

    // Test already sorted
    LinkedList list2;
    list2.add(1);
    list2.add(2);
    list2.add(3);
    list2.bubbleSort();
    cout << endl << "Already sorted    : ";
    list2.display();

    // Test reverse sorted (2 elements)
    LinkedList list3;
    list3.add(99);
    list3.add(5);
    list3.bubbleSort();
    cout << "2 elements sorted : ";
    list3.display();

    // Test single element & empty
    LinkedList list4;
    list4.add(7);
    list4.bubbleSort();
    cout << "1 element         : ";
    list4.display();

    LinkedList emptyList;
    emptyList.bubbleSort();
    cout << "Empty list        : ";
    emptyList.display();

    return 0;
}
