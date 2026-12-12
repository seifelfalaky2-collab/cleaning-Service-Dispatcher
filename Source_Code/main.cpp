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

class requestqueue{
private:
detailsOFrequest arr[MAX_SIZE];
int front;
int rear;
int count;

public:
requestqueue(){
  front =-1; 
  rear =-1; 
  count =0;
}
bool isempty(){
return count == 0;
}

bool isfull(){
return count == MAX_SIZE;
}

int size(){
return count;
}

bool enqueue(detailsOFrequest& r){
  if (isfull()){ 
cout << "The waiting list is full" << endl;
  return false;
}
  
if (isempty()){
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

bool dequeue(detailsOFrequest& r){
if (isempty()){
cout << "Waiting list is empty" << endl;
return false;
}

r = arr [front];
if(count==1){
front = rear = -1;
}
else {
front = (front + 1)% MAX_SIZE;
}
count--;
return true;
}

detailsOFrequest peek(){
if (isempty()){
cout << "No pending requests" << endl;
 return detailsOFrequest();
}
return arr[front];
}

bool removebyid(int id, detailsOFrequest& removed){
 if(isempty()){
return false;
}
detailsOFrequest temp[MAX_SIZE];
int n=0;
 bool found=false;
  
for(int i=0;i<count;i++){
int e=(front + i) % MAX_SIZE;
if(!found && arr[e].requestid==id){
  removed=arr[e];
found=true;
}
else{
 temp[n++]=arr[e];
  }
}
 if(!found){
   return false;
 }
 for(int i=0;i<n;i++){
   arr[i]=temp[i];
 }
 count=n;
 if(n==0){
   front=rear=-1;
 }
 else{
   front=0;
   rear=n-1;
 }
 return true;
}

bool hasstaffrequest(int staffid){
 for(int i=0;i<count;i++){
  int e= (front + i) % MAX_SIZE; 
  if(arr[e].staffid == staffid){
    return true;
   }
 } 
  return false;
}

void display(){
if (isempty()){
cout<<"No Pending requests"<<endl;
return;
}
cout<<"Pending requests:"<<endl;
  int i = front;
for(int j =0;j<count;j++){
  cout<<"ID:"<<arr[i].requestid<<endl;
  cout << "Customer: " << arr[i].customername << endl;
  cout << "Service: " << arr[i].servicetype << endl;
  cout << "------------------------------------" << endl;
 i = (i+1) % MAX_SIZE;
    }
  }
};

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

class bstrequest{
private:
struct node {
detailsOFrequest data;
node* left;
node* right;
node (detailsOFrequest& r){
 data=r;
 left=nullptr;
 right=nullptr;
}
};
node* root;
node*insert(node*current,detailsOFrequest& r){
if ( current == nullptr){
return new node(r);
}
if(r.requestid < current-> data.requestid ) {
current->left = insert (current->left,r);
}
else if (r.requestid > current->data.requestid )
{
current->right = insert (current->right,r);
}
return current;
}
node*search(node*current,int id){
if (current == nullptr || current->data.requestid == id){
return current;
}
if(id < current->data.requestid){
return search ( current->left,id);
}
return search ( current->right,id);
}
node* findmin(node* current){
while(current !=nullptr && current->left !=nullptr){
current =current->left;
}
return current;
}
node* deletenode(node* current, int id){
  if (current == nullptr){
return current;
}
if(id < current-> data.requestid ){
current->left = deletenode(current->left,id);
}
else if (id > current-> data.requestid)
{
current->right = deletenode(current->right,id);
}
else{
if(current->left==nullptr && current->right==nullptr){
  delete current;
  return nullptr;
}
else if(current->left==nullptr){
node* temp=current->right;
  delete current;
  return temp;
}
else if(current->right==nullptr){
node* temp=current->left;
  delete current;
  return temp;
}
node* temp=findmin(current->right);
current->data=temp->data;
current->right=deletenode(current->right,temp->data.requestid);
}
return current;
}
void inorder(node* current){
if ( current == nullptr){
return;
  }
inorder(current->left);
cout<<"Id: "<<current->data.requestid<<" | Customer: "<<current->data.customername<<" | Service: "<<current->data.servicetype<<" | Status:"<<current->data.status<<endl<<"****"<<endl;
inorder(current->right);
}
void preorder(node* current){
if (current == nullptr){
return;
}
cout<<"Id: "<<current->data.requestid<<" | Customer: "<<current->data.customername<<" | Service: "<<current->data.servicetype<<" | Status:"<<current->data.status<<endl<<"****"<<endl;
preorder(current->left);
preorder(current->right);
}

void postorder(node* current){
if ( current == nullptr){
return;
}
postorder(current->left);
postorder(current->right);
cout<<"Id: "<<current->data.requestid<<" | Customer: "<<current->data.customername<<" | Service: "<<current->data.servicetype<<" | Status:"<<current->data.status<<endl<<"****"<<endl;
}

public:
bstrequest(){
root=nullptr;
}
bool requestexists(int id){
return search(root, id) != nullptr;
}
bool insertrequest(detailsOFrequest& r){
if (search(root, r.requestid) != nullptr){
return false;
}
root = insert(root, r);
return true;
}
bool updatestatus(int id,string& status){
node* result = search(root, id);
if (result == nullptr) {
  return false;
}
result->data.status = status;
return true;
}
bool assignworker(int id,int staffid){
  node* result = search(root, id);
 if (result == nullptr){
return false;
}
result->data.staffid=staffid;
result->data.status="In progress";
 return true;
}
bool getrequest(int id,detailsOFrequest& r){
  node* result = search(root, id);
 if (result == nullptr){
return false;
 }
r= result->data;
return true;
}
void searchrequest(int id){
node* result = search(root, id);
 if (result == nullptr) {
cout << "Request not found" << endl;
return;
 }
cout << "Request found" << endl;
cout << "ID: " << result->data.requestid << endl;
cout << "Customer: " << result->data.customername << endl;
cout << "Service: " << result->data.servicetype << endl;
cout << "Status: " << result->data.status << endl;
}
bool deleterequest(int id){
if(!requestexists(id)){
  cout << "Request not found" << endl;
return false;
}
root=deletenode(root,id);
cout << "Request deleted" << endl;
return true;
}
void displayinorder(){
  if(root==nullptr){
    cout << "Request tree is empty" << endl;
return ;
  }
 cout << "---Inorder requests---" << endl;
  inorder(root);
}
void displaypreorder(){
if(root==nullptr){
 cout << "Request tree is empty" << endl;
return ;
}
 cout << "---Preorder requests---" << endl;
  preorder(root);
}
void displaypostorder(){
if(root==nullptr){
cout << "Request tree is empty" << endl;
return ;
}
cout << "---Postorder requests---" << endl;
postorder(root);
}
};

void sortrequests(requestqueue& pendingrequests){
if(pendingrequests.isempty()){
cout<<"No pending requests"<<endl;
return;
}
  
detailsOFrequest temp[MAX_SIZE];
int n=0;
while(!pendingrequests.isempty()){
pendingrequests.dequeue(temp[n]);
n++;
}

for(int i=1;i<n;i++){
  detailsOFrequest key=temp[i];
  int j=i-1;

while(j>=0 && (temp[j].price < key.price || temp[j].price == key.price && temp[j].requestid > key.requestid)){
  temp[j+1] = temp[j];
  j--;
}
temp[j+1] = key;
}
for(int i=0;i<n;i++){
 pendingrequests.enqueue(temp[i]); 
}
cout<<"Requests sorted successfully"<<endl;
}

int main(){
finishedrequststack completedvisits;
requestqueue pendingrequests;
requestqueue assignedrequests;
listOFstaff staff;  
bstrequest requesttree;
int nextrequestid=1;
  
staff.addstaff(1,"saif",true);  
staff.addstaff(2,"Esaf",true);  
staff.addstaff(3,"Khaled",false);  
staff.addstaff(4,"Omar",true);  
staff.addstaff(5,"Anton",false);

int mchoice;
do{
cout<<endl<<"================="<<endl;
cout<<endl<<"CLEANING SERVICE DISPATCHER"<<endl;
cout<<endl<<"================="<<endl;
cout<<endl<<"---Main Menu---"<<endl;
cout<<"1.Customer"<<endl;
cout<<"2.Admin"<<endl;
cout<<"3.Exit"<<endl;
cout<<"Enter your choice: ";
if(!(cin>>mchoice)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
continue;  
}
  
switch (mchoice){
case 1:{
  int servicechoice,confirmchoice;
cout<<"---Customer menu---"<<endl;
detailsOFrequest r;
 
cout<<"Enter Customer Name: ";
getline(cin>>ws,r.customername);
if(r.customername==""){
cout<<"Customer name cannot be empty"<<endl;
 break;
}
cout<<"Enter Address: ";
getline(cin>>ws,r.address);
if(r.address==""){
cout<<"address cannot be empty"<<endl;
 break;
}
  
cout<<endl<<"----Avaliable Services----"<<endl;
cout<<"1.Home cleaning   - price: 1000 "<<endl;
cout<<"2.Pool cleaning   - price: 1870"<<endl;
cout<<"3.Car cleaning   - price: 790 "<<endl;
cout<<"Choose service:  "<<endl;
if(!(cin>>servicechoice)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
break;  
}
  
switch(servicechoice){
  case 1:
  r.servicetype="Home cleaning";
  r.price=1000;
  break;
  
  case 2:
  r.servicetype="Pool cleaning";
  r.price=1870;    
  break;
  
  case 3:
  r.servicetype="Car cleaning";
  r.price=790;    
  break;

  default:
  cout<<"invaild choice"<<endl;
  break;
}  

if(servicechoice>=1 && servicechoice<=3){
cout<<endl<<"---Request summary--- "<<endl;
cout<<"Customer name: "<<r.customername<<endl<<"Address: "<<r.address<<endl<<"Service: "<<r.servicetype<<endl<<"Price: "<<r.price<<endl; 
cout<<"1.Confirm request"<<endl;
cout<<"2.Cancel request"<<endl;
cout<<"Enter choice: "<<endl;
if(!(cin>>confirmchoice)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
break;  
}
  
if(confirmchoice==1){
 if(pendingrequests.isfull()){
    cout<<"Sorry,The waiting list is full"<<endl;
    break;
  }
r.requestid=nextrequestid;

while(requesttree.requestexists(r.requestid)){
nextrequestid++;
r.requestid=nextrequestid;
}
  r.status="Pending";

  if(requesttree.insertrequest(r)){
    if(pendingrequests.enqueue(r)){
      nextrequestid++;
      cout<<"Your request has been submitted"<<endl<<"Your request ID: "<<r.requestid<<endl;
    }
    else{
  requesttree.deleterequest(r.requestid);  
  cout<<"Your request couldnot be added to waiting list"<<endl;
  } 
}
else{
cout<<"Request ID already exist.Request not submitted"<<endl;
 }
}    
else if(confirmchoice==2){
cout<<"Request cancelled"<<endl;
}
else{
  cout<<"Invaild choice.Order not submitted."<<endl;
 }
}
break;
}
  
case 2:{
string pass;
cout<<"Enter admin password: "<<endl;
cin>>pass;
  if(pass=="12345"){
cout<<"--Welcome to admin menu-- "<<endl;
int achoice;

do{
cout<<"1.Sort requests"<<endl;
cout<<"2.Assigne Request"<<endl;
cout<<"3.complete Request"<<endl;
cout<<"4.Display Pending Request"<<endl;
cout<<"5.Display Completed Visits"<<endl;
cout<<"6.pop last completed visit"<<endl;
cout<<"7.Top of completed visit"<<endl;
cout<<"8.front pending request "<<endl;
cout<<"9.Add Staff"<<endl;
cout<<"10.Delete Staff"<<endl;
cout<<"11.Search Staff"<<endl;
cout<<"12.Display Staff"<<endl;
cout<<"13.Find Available Worker"<<endl;
cout<<"14.Change staff status"<<endl;
cout<<"15.Search Request by ID"<<endl;
cout<<"16.Delete Request by ID "<<endl;
cout<<"17.Display requests tree"<<endl;
cout<<"18.Back to main menu"<<endl;
cout<<endl<<"Enter your choice: ";
if(!(cin>>achoice)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
continue;  
}
  
switch (achoice){
  case 1:{
  sortrequests(pendingrequests);
  break;
  }
  
  case 2:{
  if(pendingrequests.isempty()){
    cout<<"No pending requests"<<endl;
    break;
  }
   if(assignedrequests.isfull()){
    cout<<"Assigned request list is full."<<endl;
    break;
  }
  
  staffnode* worker=staff.findAvailableWorker();
  if(worker==nullptr){
    cout<<"No available workers. Request remain in the waiting list."<<endl;
      break;
  }
  
detailsOFrequest r=pendingrequests.peek();
 if(!requesttree.assignworker(r.requestid,worker->data.staffid)){
  cout<<"Request not found"<<endl;
  break;
 }
  if( pendingrequests.dequeue(r)){
    r.staffid=worker->data.staffid;
    r.status="In progress";
 if( assignedrequests.enqueue(r)){
   worker->data.available=false;
    cout<<endl<<"------Request assigned----- "<<endl;
    cout<<"Id: "<<r.requestid<<endl;
    cout<<"Customer: "<<r.customername<<endl;
    cout<<"Address: "<<r.address<<endl;
    cout<<"Service: "<<r.servicetype<<endl;
    cout<<"price: "<<r.price<<endl;
    cout<<"Status: "<<r.status<<endl;
    cout<<"Worker Id: "<<worker->data.staffid<<endl;
    cout<<"Worker: "<<worker->data.staffname<<endl;
   }
  }
 break;
}
  
case 3:{
  if(assignedrequests.isempty()){
    cout<<"No assigned requests"<<endl;
    break;
  }
  if(completedvisits.isfull()){
    cout<<"History is full"<<endl;
    break;
  }
 detailsOFrequest r=assignedrequests.peek();
staffnode* worker=staff.findstaff(r.staffid);
  if(worker==nullptr){
    cout<<"Assigned worker not found."<<endl;
      break;
  }
if(worker->data.available){
  cout<<"Worker is available already"<<endl;
  break;
  }
  if(assignedrequests.dequeue(r)){
    r.status="Completed";
    requesttree.updatestatus(r.requestid,r.status);
    completedvisits.push(r);
     staff.makeavailable(r.staffid);
    
    cout<<endl<<" Request added to complete visits "<<endl;
    cout<<"Id: "<<r.requestid<<endl;
    cout<<"Customer: "<<r.customername<<endl;
    cout<<"Address: "<<r.address<<endl;
    cout<<"Service: "<<r.servicetype<<endl;
    cout<<"price: "<<r.price<<endl;
    cout<<"Status: "<<r.status<<endl;
    cout<<"Worker Id: "<<worker->data.staffid<<endl;
    cout<<"Worker: "<<worker->data.staffname<<endl;
    cout<<" Worker is now avaliable "<<endl;
   }
  break;
}
  
case 4:{
  pendingrequests.display();
  cout<<"Pending count: "<<pendingrequests.size()<<endl;
  break;
}

case 5:{
  completedvisits.display();
  cout<<"Completed count: "<<completedvisits.size()<<endl;
  break;
}
  
case 6:{
 detailsOFrequest r;
if(completedvisits.pop(r)){
cout<<"Successfully removed last completed visit"<<endl;
cout<<"Id:"<<r.requestid<<" | Customer"<<r.customername<<" | Address:"<<r.address<<" | Service:"<<r.servicetype<<endl;
  }else{
  cout<<"No history to remove."<<endl;
  }
  break;
}
  
case 7:{
if(completedvisits.isempty()){
cout<<"There is no history"<<endl;
  }else{
detailsOFrequest r=completedvisits.peek();
cout<<"--last completed visit--"<<endl;
cout<<"Id:"<<r.requestid<<" | Customer:"<<r.customername<<" | Address:"<<r.address<<" | Service:"<<r.servicetype<<endl;
}
break;
}
  
case 8:{
if(pendingrequests.isempty()){
cout<<"No pending requests"<<endl;
 }else{
detailsOFrequest r=pendingrequests.peek();
cout<<"--next pending request--"<<endl;
cout<<"Id:"<<r.requestid<<"\nCustomer:"<<r.customername<<"\nService:"<<r.servicetype<<endl;
  }
break;
}

case 9:{
int id;
string name;
int status;

cout<<"Enter Staff ID: ";
if(!(cin>>id)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
break;  
}
if(id<=0){
 cout<<"Staff ID must be positive"<<endl;
  break;
  }

  cout<<"Enter Staff name: ";
  getline(cin>>ws,name);
  
 if(name ==""){
    cout<<"Staff name cannot be empty"<<endl;
    break;
  }
  
  cout<<"Available?(1=yes,0=no):";
  if(!(cin>>status)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
break;  
}
  if(status!=0 && status!=1){
  cout<<"Status must be 1 or 0"<<endl;
  break;
  }
  staff.addstaff(id,name,status);
  break;
}
  
case 10:{
int id;
cout<<"Enter Staff ID to delete: ";
if(!(cin>>id)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid staff id"<<endl;
break;  
}

 staffnode* worker=staff.findstaff(id);
if(worker==nullptr){
  cout<<"Staff not found."<<endl;
  break;
  } 

if(!worker->data.available){
  cout<<"Worker may be in mission.Canot delete this worker now"<<endl;
  break;
  } 
  
staff.deletestaff(id);
  break;
}
  
case 11:{
int id;
cout<<"Enter Staff ID to search: ";
if(!(cin>>id)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
break;  
}
staff.searchstaff(id);
break;
}
  
case 12:{
   staff.display();
  break;
}
  
case 13:{
staffnode* worker=staff.findAvailableWorker();
if(worker!=nullptr){
  cout<<endl<<"Available Worker Found"<<endl;
  cout<<"ID: "<<worker->data.staffid<<endl;
  cout<<"Name: "<<worker->data.staffname<<endl; 
  }
  else{
    cout<<"No available Workers"<<endl;
  }
  break;
}
  
case 14:{
int id, kchoice;
cout<<"Enter Staff ID: ";
if(!(cin>>id)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
break;  
}

staffnode* worker=staff.findstaff(id);
if(worker==nullptr){
cout<<"Staff not found."<<endl;
break;
}   
cout<<"1.Make available"<<endl<<"2.Make busy"<<endl<<"Enter your choice: ";
if(!(cin>>kchoice)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid choice"<<endl;
break;  
}

if(kchoice==1){
  if(assignedrequests.hasstaffrequest(id)){
  cout<<"Worker has an assigned request now canot make available."<<endl;
  break;
  }
staff.makeavailable(id);
cout<<"Worker is now available."<<endl;
}  
 else if(kchoice==2){
   if(staff.makebusy(id)){
    cout<<"Worker is now busy."<<endl; 
   }else{
     cout<<"Worker is already busy."<<endl;
   }
 } 
else{
  cout<<"invaild choice"<<endl;
}
break;
}
  
case 15:{
int id;
cout<<"Enter Request ID: ";
if(!(cin>>id)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
break;  
}
requesttree.searchrequest(id);
break;
}

case 16:{
int id;
cout<<"Enter Request ID to delete: ";
if(!(cin>>id)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
break;  
}

detailsOFrequest r;
if(!requesttree.getrequest(id,r)){
  cout<<"Request not found"<<endl;
  break;
}

if(r.status=="Completed"){
  cout<<"Request is completed and kept in history. It cannot be deleted."<<endl;
  break;
}

detailsOFrequest removed;
if(pendingrequests.removebyid(id,removed)){
  requesttree.deleterequest(id);
  cout<<"Pending request removed from the waiting list."<<endl;
}
else if(assignedrequests.removebyid(id,removed)){
  requesttree.deleterequest(id);
  staff.makeavailable(removed.staffid);
  cout<<"Assigned request cancelled. Worker is now available."<<endl;
}
else{
  requesttree.deleterequest(id);
  cout<<"Request was not in any queue. Removed from the tree only."<<endl;
}
break;
}

case 17:{
int tc;
cout<<endl<<"Choose display form"<<endl;
cout<<"1.inorder traversal"<<endl;
cout<<"2.preorder traversal"<<endl;
cout<<"3.postorder traversal"<<endl;
cout<<"Enter your choice: "<<endl;
if(!(cin>>tc)){
cin.clear();
cin.ignore(10000,'\n');
cout<<"Invalid input.Enter a number"<<endl;
break;  
}
switch(tc){
case 1:
requesttree.displayinorder();
break; 
  
case 2:
requesttree.displaypreorder();
break;
  
case 3:
requesttree.displaypostorder();
break;

default:
cout<<"invaild choice."<<endl;
}
break;
}
  
case 18:
  cout<<"Exit to main menu"<<endl;
  break;
  
default:
cout<<"Invalid choice. Try again."<<endl;
  } 
}while(achoice!=18);

}else
{
cout<<"Wrong password! return to main menu. "<<endl;
}
break;
}
  
case 3:
cout<<"Exit"<<endl;
break;
default:
cout<<"Invalid choice"<<endl;
 } 
}while(mchoice !=3);  
return 0;
}
