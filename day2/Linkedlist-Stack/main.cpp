#include <iostream>
using namespace std;

class Node {

public:
  Node *next;
  int data;

  Node(int data) {
    this->data = data;
    this->next = NULL;
  }
};

class Stack {
  Node *head;

public:
  Stack() { head = NULL; }

  Stack(const Stack &s) {
    head = NULL;

    if (s.head == NULL)
      return;

    int n = 0;
    Node *current = s.head;
    while (current != NULL) {
      n++;
      current = current->next;
    }


    int *temp = new int[n];
    current = s.head;
    for (int i = 0; i < n; i++) {
      temp[i] = current->data;
      current = current->next;
    }

    for (int i = n - 1; i >= 0; i--) {
      push(temp[i]);
    }
    delete[] temp;
  }

  Stack &operator=(const Stack &s) {
    if (this == &s)
      return *this;
    clear();

    if (s.head == NULL)
      return *this;

    int n = 0;
    Node *current = s.head;
    while (current != NULL) {
      n++;
      current = current->next;
    }

    int *temp = new int[n];
    current = s.head;
    for (int i = 0; i < n; i++) {
      temp[i] = current->data;
      current = current->next;
    }

    for (int i = n - 1; i >= 0; i--) {
      push(temp[i]);
    }
    delete[] temp;
    return *this;
  }

  void push(int data) {
    Node *node = new Node(data);
    node->next = head;
    head = node;
  }

  int pop() {
    if (head == NULL) {
      throw "Stack is empty, cannot pop.";
    }
    /// save the top node the one we want to delete
    Node *temp = head;

    /// backup its value to return it
    int val = temp->data;

    /// move the head to the next
    head = head->next;

    /// delete that temp (free memory)
    delete temp;

    /// return the value we backed up
    return val;
  }

  int peek() {
    if (head == NULL) {
      throw "Stack is empty, cannot peek.";
    }
    return head->data;
  }

  bool isEmpty() { return head == NULL; }

  int size() {
    int n = 0;
    Node *current = head;
    while (current != NULL) {
      n++;
      current = current->next;
    }
    return n;
  }

  void clear() {
    Node *current = head;
    while (current != NULL) {
      Node *temp = current;
      current = current->next;
      delete temp;
    }
    head = NULL;
  }

  void display() {
    Node *current = head;
    if (current == NULL) {
      cout << "Stack is empty" << endl;
      return;
    }
    cout << "Top -> ";
    while (current != NULL) {
      cout << current->data << "\t";
      current = current->next;
    }
    cout << endl;
  }

  ~Stack() { clear(); }
};

int main() {
  Stack s;

  s.push(10);
  s.push(20);
  s.push(30);
  s.push(40);
  cout << "After pushing 10, 20, 30, 40:" << endl;
  s.display();
  cout << "Size: " << s.size() << endl;

  cout << "Peek: " << s.peek() << endl;

  s.pop();
  cout << "After pop:" << endl;
  s.display();

  s.pop();
  cout << "After pop:" << endl;
  s.display();


  s.clear();
  cout << endl << "After clear:" << endl;
  s.display();

  try {
    s.pop();
  } catch (const char *msg) {
    cout << "Caught: " << msg << endl;
  }

  try {
    s.peek();
  } catch (const char *msg) {
    cout << "Caught: " << msg << endl;
  }

  return 0;
}
