#include <iostream>
#include <string>
using namespace std;

const int MAX_SIZE = 100;

class request {
public:
int id;
string customername;
string servicetype;
};

class stack {
private:
request arr [MAX_SIZE];
int top;

public:
stack() : top (-1) {}
bool isempty() const {
  return top == MAX_SIZE -1;
}
bool isfull() const {
  return top == MAX_SIZE -1;
}
bool push (const request & r) {
  if (isfull()){
cout<<"History is full"<< endl;
return false ;
  }
arr [++top] = r;
cout<<"visit added to history"<< endl;
return true ;
}

bool pop ( request & r) {
  if (isempty()){
cout<<"There is no history"<< endl;
return false ;
  }
r = arr [top--] = r;
cout<<"Last visit removed"<< endl;
return true ;
}
request peek () const {
  if(isempty ()) {
cout<<"There is no history"<<endl;
return request();
  }
return arr[top];
}
void display () conest {
  if (isempty ()) {
cout<<"There is no data"<<endl;
return;
  }
cout<<endl<<"Recent completed visits "<<endl;

for (int i = top; i>=0; i--) {
cout<<"ID:"<<arr[i].id<<endl;
cout<<"Customer:"<<arr[i].customername<<endl;
cout<<"Service:"<<arr[i].servicetype<<endl;
cout<<"------------------------------------------"<<endl;
       }
     }
}:

class queue {
private:
request arr [MAX_SIZE];
int front;
int rear;
int count;


public:
queue () : front (-1), rear(-1), count(0) {}
bool isempty() const {
  return count == 0;
}
bool isfull() const {
  return count == MAX_SIZE;

}
bool enqueue(const request& r) {
        if (isfull()) {
            cout << "The waiting list is full" << endl;
            return false;
        }

        if (isempty()) {
            front = rear = 0;
        }
        else {
            rear = (rear + 1) % MAX_SIZE;
        }

        arr[rear] = r;
        count++;

        cout << "Request added successfully" << endl;
        return true;
    }

    bool dequeue(request& r) {
        if (isempty()) {
            cout << "Waiting list is empty" << endl;
            return false;
        }

        r = arr[front];

        if (count == 1) {
            front = rear = -1;
        }
        else {
            front = (front + 1) % MAX_SIZE;
        }

        count--;
        return true;
    }

    request peek() const {
        if (isempty()) {
            cout << "No pending requests" << endl;
            return request();
        }

        return arr[front];
    }

    void display() const {
        if (isempty()) {
            cout << "No pending requests" << endl;
            return;
        }

        cout << "Pending requests:" << endl;

        int i = front;

        for (int j = 0; j < count; j++) {
            cout << "ID: " << arr[i].id << endl;
            cout << "Customer: " << arr[i].customername << endl;
            cout << "Service: " << arr[i].servicetype << endl;
            cout<<"------------------------------------------"<<endl;

            i = (i + 1) % MAX_SIZE;
        }
    }
}:





























