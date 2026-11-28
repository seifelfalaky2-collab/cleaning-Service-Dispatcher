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






























