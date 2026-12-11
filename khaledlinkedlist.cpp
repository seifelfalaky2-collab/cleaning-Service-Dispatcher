#include <iostream>
#include <string>
using namespace std;
struct staff{
int staffid;
string staffname;
bool available;
};

struct staffnode{
staff data;
staffnode* next;
};

class listOFstaff{
private:
staffnode* head;
public:
listOFstaff(){
head=nullptr;
}
bool addstaff(int id,string name,bool available){
if(findstaff(id)!=nullptr){
cout<<"Staff ID already exists"<<endl;
return false;
}

staffnode* newnode= new staffnode;
newnode->data.staffid=id;
newnode->data.staffname=name;
newnode->data.available=available;
newnode->next=nullptr;

if(head==nullptr){
head=newnode;
}
else{
staffnode* current=head;

while(current->next!=nullptr){
current = current->next;
}
current->next=newnode;
}
cout<<"Staff added successfully"<<endl;
return true;
}

staffnode* findstaff(int id){
staffnode* current=head;

while(current!=nullptr){
if(current->data.staffid==id){
return current;
}
  current=current->next;
}
 return nullptr;
}

bool deletestaff(int id){
if(head==nullptr){
cout<<"staff list is empty"<<endl;
return false;
}
staffnode* current=head;
staffnode* previous=nullptr;

while(current != nullptr && current->data.staffid!=id){
previous=current;
current=current->next;
}
if(current==nullptr){
cout<<"Staff ID not found"<<endl;
return false;
}
if(previous==nullptr){
head=current->next;
}
 else{
previous->next=current->next;
  }
 delete current;
cout<<"Staff deleted successfully"<<endl;
return true;
}

void searchstaff(int id){
staffnode* current= findstaff(id);
if(current==nullptr){
cout<<"Staff ID not found"<<endl;
return;
}
cout<<endl<<"Staff found"<<endl;
cout<<"ID:"<<current->data.staffid<<endl;
cout<<"Name:"<<current->data.staffname<<endl;
cout<<"Status:"<<(current->data.available?"Available":"Busy")<<endl;
}

staffnode* findAvailableWorker(){
staffnode* current=head;
while(current!=nullptr){
if(current->data.available){
return current;
}
current=current->next;
}
return nullptr;
}

bool makebusy(int id){
staffnode* current= findstaff(id);
if(current==nullptr){
cout<<"Staff ID not found"<<endl;
return false;
}
if(!current->data.available){
cout<<"Staff is already busy"<<endl;
return false;
}
current->data.available=false;
cout<<"Staff status changed to busy"<<endl;
return true;
}

bool makeavailable(int id){
staffnode* current= findstaff(id);
if(current==nullptr){
cout<<"Staff ID not found"<<endl;
return false;
}
current->data.available=true;
cout<<"Staff status changed to Available"<<endl;
return true;
}

void display(){
if(head==nullptr){
cout<<"There is no staff"<<endl;
return ;
}
cout<<"--Staff Availability--"<<endl;
staffnode* current= head;

while(current!=nullptr){
cout<<"Staff ID:"<<current->data.staffid<<endl;
cout<<"Name:"<<current->data.staffname<<endl;
cout<<"Status:"<<(current->data.available?"Available":"Busy")<<endl;
cout<<"--------"<<endl;
current=current->next;
}
}
};
