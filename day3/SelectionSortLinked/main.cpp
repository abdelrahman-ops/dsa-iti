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

    void swapNodes(Node *a, Node *b)
    {
        if (a == b)
            return;

        if (a->next == b)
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
        else
        {
            Node *aPrev = a->prev;
            Node *aNext = a->next;
            Node *bPrev = b->prev;
            Node *bNext = b->next;

            b->prev = aPrev;
            b->next = aNext;
            a->prev = bPrev;
            a->next = bNext;

            if (aPrev != NULL)
                aPrev->next = b;
            else
                head = b;

            aNext->prev = b;
            bPrev->next = a;

            if (bNext != NULL)
                bNext->prev = a;
            else
                tail = a;
        }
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

    void selectionSort()
    {
        if (head == NULL || head->next == NULL)
            return;

        Node *current = head;
        while (current != NULL)
        {
            Node *minNode = current;
            Node *runner = current->next;

            while (runner != NULL)
            {
                if (runner->data < minNode->data)
                {
                    minNode = runner;
                }
                runner = runner->next;
            }

            if (minNode != current)
            {
                swapNodes(current, minNode);
                current = minNode->next;
            }
            else
            {
                current = current->next;
            }
        }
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

    cout << "Before Selection Sort: ";
    list1.display();

    list1.selectionSort();

    cout << "After Selection Sort : ";
    list1.display();

    cout << "Reverse (via prev)   : ";
    list1.displayReverse();

    LinkedList list2;
    list2.add(1);
    list2.add(2);
    list2.add(3);
    list2.selectionSort();
    cout << endl << "Already sorted       : ";
    list2.display();

    LinkedList list3;
    list3.add(50);
    list3.add(40);
    list3.add(30);
    list3.add(20);
    list3.add(10);
    list3.selectionSort();
    cout << "Reverse sorted       : ";
    list3.display();
    cout << "Reverse (via prev)   : ";
    list3.displayReverse();

    LinkedList list4;
    list4.add(99);
    list4.add(5);
    list4.selectionSort();
    cout << "2 elements sorted    : ";
    list4.display();

    LinkedList list5;
    list5.add(7);
    list5.selectionSort();
    cout << "1 element            : ";
    list5.display();

    LinkedList emptyList;
    emptyList.selectionSort();
    cout << "Empty list           : ";
    emptyList.display();

    return 0;
}
