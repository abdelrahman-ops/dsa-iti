#include <iostream>
using namespace std;

class CircularQueue {
  static const int CAPACITY = 5;
  int arr[CAPACITY];
  int Front;
  int Rear;

public:
  CircularQueue() {
    Front = -1;
    Rear = -1;
  }

  void enqueue(int value) {
    if (full()) {
      throw "Queue is full, cannot enqueue.";
    }
    if (empty()) {
      Front = 0;
      Rear = 0;
    } else {
      Rear = (Rear + 1) % CAPACITY;
    }
    arr[Rear] = value;
  }

  void dequeue() {
    if (empty()) {
      throw "Queue is empty, cannot dequeue.";
    }
    if (Front == Rear) {
      /// last element removed -> reset to empty state
      Front = -1;
      Rear = -1;
    } else {
      Front = (Front + 1) % CAPACITY;
    }
  }

  int front() {
    if (empty()) {
      throw "Queue is empty, no front element.";
    }
    return arr[Front];
  }

  int back() {
    if (empty()) {
      throw "Queue is empty, no back element.";
    }
    return arr[Rear];
  }

  bool empty() { return Front == -1; }

  bool full() {
      return !empty() && (Rear + 1) % CAPACITY == Front;
      }

  int size() {
    if (empty()) {
      return 0;
    }
    return (Rear - Front + CAPACITY) % CAPACITY + 1;
  }

  void display() {
    if (empty()) {
      cout << "Queue is empty" << endl;
      return;
    }
    cout << "Front -> ";
    int i = Front;
    while (true) {
      cout << arr[i] << "\t";
      if (i == Rear)
        break;
      i = (i + 1) % CAPACITY;
    }
    cout << "<- Back" << endl;
  }
};

int main() {
  CircularQueue q;

  cout << "Initial empty: " << (q.empty() ? "true" : "false")
       << ", size: " << q.size() << endl;

  /// fill queue to capacity (5)
  q.enqueue(10);
  q.enqueue(20);
  q.enqueue(30);
  q.enqueue(40);
  q.enqueue(50);
  cout << endl << "After enqueue 10, 20, 30, 40, 50:" << endl;
  q.display();
  cout << "Front: " << q.front() << ", Back: " << q.back()
       << ", Size: " << q.size() << ", Full: " << (q.full() ? "true" : "false")
       << endl;

  /// test enqueue on full queue
  try {
    q.enqueue(60);
  } catch (const char *msg) {
    cout << "Caught: " << msg << endl;
  }

  /// dequeue 2 elements (no shifting!)
  q.dequeue();
  q.dequeue();
  cout << endl << "After 2 dequeues:" << endl;
  q.display();
  cout << "Front: " << q.front() << ", Back: " << q.back()
       << ", Size: " << q.size() << endl;

  /// enqueue 2 more elements (tests modulo wrap-around)
  q.enqueue(60);
  q.enqueue(70);
  cout << endl << "After enqueue 60, 70 (wrapped around):" << endl;
  q.display();
  cout << "Front: " << q.front() << ", Back: " << q.back()
       << ", Size: " << q.size() << ", Full: " << (q.full() ? "true" : "false")
       << endl;

  /// empty the queue completely
  while (!q.empty()) {
    cout << "Dequeuing front (" << q.front() << ")..." << endl;
    q.dequeue();
  }
  cout << endl << "After emptying:" << endl;
  q.display();
  cout << "Size: " << q.size() << ", Empty: " << (q.empty() ? "true" : "false")
       << endl;

  /// test dequeue / front / back on empty queue
  try {
    q.dequeue();
  } catch (const char *msg) {
    cout << "Caught: " << msg << endl;
  }

  try {
    q.front();
  } catch (const char *msg) {
    cout << "Caught: " << msg << endl;
  }

  /// verify reuse after full empty
  q.enqueue(100);
  cout << endl << "After re-enqueue 100:" << endl;
  q.display();
  cout << "Front: " << q.front() << ", Back: " << q.back()
       << ", Size: " << q.size() << endl;

  return 0;
}
