#include <iostream>
using namespace std;

class Node {

public:
  Node *next;
  long long data;

  Node(long long data) {
    this->data = data;
    this->next = NULL;
  }
};

class Stack {
  Node *head;

public:
  Stack() {
      head = NULL;
    }

  void push(long long data) {
    Node *node = new Node(data);
    node->next = head;
    head = node;
  }

  long long pop() {
    if (head == NULL) {
      throw "Stack is empty, cannot pop.";
    }
    Node *temp = head;
    long long val = temp->data;
    head = head->next;
    delete temp;
    return val;
  }

  bool isEmpty() { return head == NULL; }

  ~Stack() {
    while (head != NULL) {
      Node *temp = head;
      head = head->next;
      delete temp;
    }
  }
};

long long factorial(int n) {
  if (n < 0) {
    throw "Factorial of negative number is undefined.";
  }

  Stack s;

  int current = n;
  while (current > 1) {
      cout << "Push frame: " << current << " * fact(" << current - 1 << ")" << endl;
    s.push(current);
    current--;
  }
    cout << "Push base case: 1" << endl;
  s.push(1);


  while (!s.isEmpty()) {
    long long returnVal = s.pop();

    if (s.isEmpty()) {
      return returnVal;
    }

    long long caller = s.pop();
    long long computed = caller * returnVal;

      cout << "Pop " << returnVal << " and " << caller << " -> multiply ("
           << caller << " * " << returnVal << " = " << computed << ") -> push "
           << computed << endl;

    s.push(computed);
  }

  return 1;
}

int main() {
  try {
    cout << "5! = " << factorial(5) << endl ;

  } catch (const char *msg) {
    cout << "Error: " << msg << endl;
  }

  return 0;
}
