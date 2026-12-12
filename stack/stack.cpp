#include <iostream>
#include <string>
using namespace std;
const int MAX_SIZE = 100;

class detailsOFrequest{
public:
int requestid;
int staffid=0;
string customername;
string servicetype;
string status;
string address;
double price;
};

class finishedrequststack{
private:
detailsOFrequest arr[MAX_SIZE];
int top;

public:
finishedrequststack(){
 top=-1;
}
bool isempty(){
return top == -1;
}
bool isfull(){
return top == MAX_SIZE -1;
}
int size(){
return top + 1;
}
bool push(detailsOFrequest& r){
if (isfull()){
cout<<"History is full"<< endl;
return false ;
}
arr [++top] = r;
cout<<"visit added to history"<< endl;
return true ;
}

bool pop(detailsOFrequest& r){
if (isempty()){
cout<<"There is no history"<< endl;
return false ;
}
r = arr [top--];
cout<<"Last visit removed"<< endl;
return true ;
}
detailsOFrequest peek(){
if(isempty ()) {
cout<<"There is no history"<<endl;
return detailsOFrequest();
}
return arr[top];
}
void display(){
if (isempty()){
cout<<"There is no data"<<endl;
return;
}
cout<<endl<<"Recent completed visits "<<endl;

for (int i = top; i>=0; i--){
cout<<"ID:"<<arr[i].requestid<<endl;
cout<<"Customer:"<<arr[i].customername<<endl;
cout<<"Service:"<<arr[i].servicetype<<endl;
cout<<"------------------------------------------"<<endl;
    }
  }
};
