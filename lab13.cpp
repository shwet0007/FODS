#include <iostream>
#include <queue>
using namespace std;

class LinearQueue {
    int arr[10];
    int front, rear;
public:
    LinearQueue() { front = rear = -1; }

    void enqueue(int x) {
        if (rear == 9) cout << "Queue Overflow\n";
        else {
            if (front == -1) front = 0;
            arr[++rear] = x;
            cout << "Inserted " << x << endl;
        }
    }

    void dequeue() {
        if (front == -1 || front > rear) cout << "Queue Underflow\n";
        else cout << "Deleted " << arr[front++] << endl;
    }

    void display() {
        if (front == -1 || front > rear) cout << "Queue is empty\n";
        else {
            cout << "Queue: ";
            for (int i = front; i <= rear; i++) cout << arr[i] << " ";
            cout << endl;
        }
    }
};

class CircularQueue {
    int arr[10];
    int front, rear, size;
public:
    CircularQueue() { front = rear = -1; size = 10; }

    void enqueue(int x) {
        if ((rear + 1) % size == front) cout << "Queue Full\n";
        else {
            if (front == -1) front = 0;
            rear = (rear + 1) % size;
            arr[rear] = x;
            cout << "Inserted " << x << endl;
        }
    }

    void dequeue() {
        if (front == -1) cout << "Queue Empty\n";
        else {
            cout << "Deleted " << arr[front] << endl;
            if (front == rear) front = rear = -1;
            else front = (front + 1) % size;
        }
    }

    void display() {
        if (front == -1) cout << "Queue Empty\n";
        else {
            cout << "Queue: ";
            int i = front;
            while (true) {
                cout << arr[i] << " ";
                if (i == rear) break;
                i = (i + 1) % size;
            }
            cout << endl;
        }
    }
};

class Dequeue {
    int arr[10];
    int front, rear;
public:
    Dequeue() { front = rear = -1; }

    void insertFront(int x) {
        if (front == 0) cout << "Cannot insert at front\n";
        else if (front == -1) front = rear = 0;
        else front--;
        arr[front] = x;
    }

    void insertRear(int x) {
        if (rear == 9) cout << "Queue Full\n";
        else if (front == -1) front = rear = 0;
        else rear++;
        arr[rear] = x;
    }

    void deleteFront() {
        if (front == -1) cout << "Queue Empty\n";
        else {
            cout << "Deleted " << arr[front] << endl;
            if (front == rear) front = rear = -1;
            else front++;
        }
    }

    void deleteRear() {
        if (rear == -1) cout << "Queue Empty\n";
        else {
            cout << "Deleted " << arr[rear] << endl;
            if (front == rear) front = rear = -1;
            else rear--;
        }
    }

    void display() {
        if (front == -1) cout << "Queue Empty\n";
        else {
            cout << "Queue: ";
            for (int i = front; i <= rear; i++) cout << arr[i] << " ";
            cout << endl;
        }
    }
};

class PriorityQueue {
    int arr[10];
    int n;
    bool ascending; 
public:
    PriorityQueue(bool order = true) { n = 0; ascending = order; }

    void insert(int x) {
        if (n == 10) cout << "Queue Full\n";
        else {
            arr[n++] = x;
            cout << "Inserted " << x << endl;
        }
    }

    void remove() {
        if (n == 0) cout << "Queue Empty\n";
        else {
            int pos = 0;
            for (int i = 1; i < n; i++) {
                if (ascending && arr[i] < arr[pos]) pos = i;
                if (!ascending && arr[i] > arr[pos]) pos = i;
            }
            cout << "Deleted (priority element): " << arr[pos] << endl;
            for (int i = pos; i < n - 1; i++) arr[i] = arr[i + 1];
            n--;
        }
    }

    void display() {
        if (n == 0) cout << "Queue Empty\n";
        else {
            cout << "Queue: ";
            for (int i = 0; i < n; i++) cout << arr[i] << " ";
            cout << endl;
        }
    }
};

struct Node {
    int data;
    Node* next;
};

class LinkedQueue {
    Node *front, *rear;
public:
    LinkedQueue() { front = rear = nullptr; }

    void enqueue(int x) {
        Node* temp = new Node{x, nullptr};
        if (!rear) front = rear = temp;
        else {
            rear->next = temp;
            rear = temp;
        }
        cout << "Inserted " << x << endl;
    }

    void dequeue() {
        if (!front) cout << "Queue Empty\n";
        else {
            cout << "Deleted " << front->data << endl;
            Node* temp = front;
            front = front->next;
            if (!front) rear = nullptr;
            delete temp;
        }
    }

    void display() {
        if (!front) cout << "Queue Empty\n";
        else {
            cout << "Queue: ";
            Node* temp = front;
            while (temp) {
                cout << temp->data << " ";
                temp = temp->next;
            }
            cout << endl;
        }
    }
};

int main() {
    LinearQueue lq;
    CircularQueue cq;
    Dequeue dq;
    PriorityQueue pqAsc(true), pqDesc(false);
    LinkedQueue linkQ;
    int choice, x;

    while (true) {
        cout << "\n--- QUEUE MENU ---\n";
        cout << "1. Linear Queue\n2. Circular Queue\n3. Dequeue\n4. Priority Queue (Ascending)\n";
        cout << "5. Priority Queue (Descending)\n6. Linked Queue\n7. Exit\nChoice: ";
        cin >> choice;

        if (choice == 7) break;
        cout << "1. Insert\n2. Delete\n3. Display\nChoice: ";
        int op; cin >> op;
        if (op == 1) { cout << "Enter value: "; cin >> x; }

        switch (choice) {
            case 1: if (op == 1) lq.enqueue(x); else if (op == 2) lq.dequeue(); else lq.display(); break;
            case 2: if (op == 1) cq.enqueue(x); else if (op == 2) cq.dequeue(); else cq.display(); break;
            case 3: if (op == 1) dq.insertRear(x); else if (op == 2) dq.deleteFront(); else dq.display(); break;
            case 4: if (op == 1) pqAsc.insert(x); else if (op == 2) pqAsc.remove(); else pqAsc.display(); break;
            case 5: if (op == 1) pqDesc.insert(x); else if (op == 2) pqDesc.remove(); else pqDesc.display(); break;
            case 6: if (op == 1) linkQ.enqueue(x); else if (op == 2) linkQ.dequeue(); else linkQ.display(); break;
            default: cout << "Invalid choice\n";
        }
    }
    return 0;
}
