#include <iostream>
#include <string>
using namespace std;

const int MAX_SIZE = 100;

class request {
public:
int id;
string customername;
string servicetype;
string status;
string address;
double price;
};

class stack {
private:
request arr [MAX_SIZE];
int top;

public:
stack() : top (-1) {}
bool isempty() const {
  return top == -1;
}
bool isfull() const {
  return top == MAX_SIZE -1;
}
int size() const {
  return top + 1;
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
r = arr [top--];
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
void display () const {
  if (isempty()) {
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
};

class queue{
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

int size() const {
  return count;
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

r = arr [front];
if(count==1) {
front = rear = -1;
}
else {
front = (front + 1)% MAX_SIZE;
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
void display () const{
  if (isempty()) {
cout<<"No Pending requests"<<endl;
  return;
  }
cout<<"Pending requests:"<<endl;
  int i = front;
for(int j =0;j<count;j++){
  cout<<"ID:"<<arr[i].id<<endl;
  cout << "Customer: " << arr[i].customername << endl;
  cout << "Service: " << arr[i].servicetype << endl;
  cout << "------------------------------------" << endl;
 i = (i+1) % MAX_SIZE;
     }
   }
 };

struct staff{
int id;
string name;
bool available;
};

struct staffnode{
staff data;
staffnode* next;
};

class stafflist{
private:
staffnode* head;
public:
stafflist():head(nullptr){}
bool addstaff(int id,const string& name,bool available){
if(findstaff(id)!=nullptr){
cout<<"Staff ID already exists"<<endl;
return false;
}

staffnode* newnode= new staffnode;
newnode->data.id=id;
newnode->data.name=name;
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

staffnode* findstaff(int id) const{
staffnode* current=head;

while(current!=nullptr){
if(current->data.id==id){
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

while(current != nullptr && current->data.id!=id){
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

void searchstaff(int id) const{
staffnode* current= findstaff(id);

if(current==nullptr){
cout<<"Staff ID not found"<<endl;
return;
}

cout<<endl<<"Staff found"<<endl;
cout<<"ID:"<<current->data.id<<endl;
cout<<"Name:"<<current->data.name<<endl;
cout<<"Status:"<<(current->data.available?"Available":"Busy")<<endl;
}

staffnode* findAvailableWorker()const{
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

void display()const{
if(head==nullptr){
cout<<"There is no staff"<<endl;
return ;
}
cout<<"--Staff Availability--"<<endl;
staffnode* current= head;

while(current!=nullptr){
cout<<"Staff ID:"<<current->data.id<<endl;
cout<<"Name:"<<current->data.name<<endl;
cout<<"Status:"<<(current->data.available?"Available":"Busy")<<endl;
cout<<"--------"<<endl;
current=current->next;
}
}

~stafflist(){
 while(head!=nullptr){
   staffnode* temp=head;
   head=head->next;
   delete temp;
      }
   }
};

class bst {
private:
struct node {
request data;
node* left;
node* right;
node ( const request& r) : data (r),left(nullptr),right(nullptr) {}
};
node* root;
node*insert(node*current,const request & r) {
if ( current == nullptr) {
return new node(r);
  }
if(r.id < current-> data.id ) {
current->left = insert (current->left,r);
  }
else if (r.id > current->data.id )
{
current->right = insert (current->right,r);
}
return current;
  }
node*search(node*current,int id ) const {
  if ( current == nullptr || current->data.id == id) {
return current;
  }
if(id < current->data.id) {
return search ( current->left,id);
  }
return search ( current->right,id);
  }
node* findmin(node* current)const{
  while(current !=nullptr && current->left !=nullptr){
    current =current->left;
  }
  return current;
}
node* deletenode(node* current, int id){
  if ( current == nullptr) {
return current;
  }
if(id < current-> data.id ) {
current->left = deletenode(current->left,id);
  }
else if (id > current-> data.id )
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
  current->right=deletenode(current->right,temp->data.id);
}
return current;
}
void inorder(node* current){
   if ( current == nullptr) {
return;
  }
inorder(current->left);
cout<<"Id: "<<current->data.id<<" | Customer: "<<current->data.customername<<" | Service: "<<current->data.servicetype<<" | Status:"<<current->data.status<<endl<<"****"<<endl;
inorder(current->right);
}
void preorder(node* current){
   if ( current == nullptr) {
return;
  }
cout<<"Id: "<<current->data.id<<" | Customer: "<<current->data.customername<<" | Service: "<<current->data.servicetype<<" | Status:"<<current->data.status<<endl<<"****"<<endl;
preorder(current->left);
preorder(current->right);
}

void postorder(node* current){
   if ( current == nullptr) {
return;
  }
postorder(current->left);
postorder(current->right);
cout<<"Id: "<<current->data.id<<" | Customer: "<<current->data.customername<<" | Service: "<<current->data.servicetype<<" | Status:"<<current->data.status<<endl<<"****"<<endl;
}

void destroy(node* current) {
if (current == nullptr) {
return;
}
 destroy(current->left);
 destroy(current->right);
delete current;
}

public:
bst() : root(nullptr) {}
~bst() {
  destroy(root);
}
bool requestexists(int id) const {
return search(root, id) != nullptr;
}
bool insertrequest(const request& r) {
if (search(root, r.id) != nullptr) {
  return false;
}
 root = insert(root, r);
  return true;
}
bool updatestatus(int id, const string& status) {
node* result = search(root, id);
if (result == nullptr) {
  return false;
}
result->data.status = status;
return true;
}
void searchrequest(int id) const {
node* result = search(root, id);
 if (result == nullptr) {
cout << "Request not found" << endl;
return;
 }
cout << "Request found" << endl;
cout << "ID: " << result->data.id << endl;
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
 cout << "---Inorder requests---" << endl;
 postorder(root);
}

};

int main(){
stack completedvisits;
queue pendingrequests;
stafflist staff;  
bst requesttree;
request customersrequest[MAX_SIZE];
int requestcount=0;  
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
cout<<"Enter your choice: "<<endl;
cin>>mchoice;

switch (mchoice){
case 1:{
  int servicechoice,confirmchoice;
cout<<"---Customer menu---"<<endl;
request r;
 
cout<<"Enter Customer Name: ";
getline(cin>>ws,r.customername);
if(r.customername.empty()){
cout<<"Customer name cannot be empty"<<endl;
 break;
}
cout<<"Enter Address: ";
getline(cin>>ws,r.address);

cout<<endl<<"----Avaliable Services----"<<endl;
cout<<"1.Home cleaning   - price: 1000 "<<endl;
cout<<"2.Pool cleaning   - price: 1870"<<endl;
cout<<"3.Car cleaning   - price: 790 "<<endl;
cout<<"Choose service:  "<<endl;
cin>>servicechoice;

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
cin>>confirmchoice;

if(confirmchoice==1){
  if(requestcount<MAX_SIZE){
r.id=nextrequestid++;
r.status="Pending";
customersrequest[requestcount]=r;
requestcount++;
cout<<"Request submitted"<<endl;
cout<<"Your request id:"<<r.id<<endl;  
}
else{
    cout<<"Sorry request list is full.Try again later."<<endl;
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
cout<<"1.Sort and register requests"<<endl;
cout<<"2.Process Next Request"<<endl;
cout<<"3.Display Pending Request"<<endl;
cout<<"4.Display Completed Visits"<<endl;
cout<<"5.pop last completed visit"<<endl;
cout<<"6.Top of completed visit"<<endl;
cout<<"7.front pending request "<<endl;
cout<<"8.Add Staff"<<endl;
cout<<"9.Delete Staff"<<endl;
cout<<"10.Search Staff"<<endl;
cout<<"11.Display Staff"<<endl;
cout<<"12.Find Available Worker"<<endl;
cout<<"13.Make Staff Busy"<<endl;
cout<<"14.Make Staff Available"<<endl;
cout<<"15.Search Request by ID"<<endl;
cout<<"16.Delete Request by ID "<<endl;
cout<<"17.Display requests tree"<<endl;
cout<<"18.Back to main menu"<<endl;
cout<<endl<<"Enter your choice: ";
cin>>achoice;

switch (achoice){
  case 1:{

    break;
  }
  
  case 2:{
  if(pendingrequests.isempty()){
    cout<<"No pending requests"<<endl;
    break;
  }
  if(completedvisits.isfull()){
    cout<<"History is full"<<endl;
    break;
  }
  staffnode* worker=staff.findAvailableWorker();
  if(worker==nullptr){
    cout<<"No available workers. Request remain in the waiting list."<<endl;
      break;
  }
  
  request r;

  if( pendingrequests.dequeue(r)){
    cout<<endl<<"Processing Request: "<<endl;
    cout<<"Id: "<<r.id<<endl;
    cout<<"Customer: "<<r.customername<<endl;
    cout<<"Service: "<<r.servicetype<<endl;
    cout<<"Worker: "<<worker->data.name<<endl;
     
    worker->data.available=false;
    r.status="Completed";
    requesttree.updatestatus(r.id,r.status);
     
    completedvisits.push(r);
  }
 break;
}

case 3:{
  pendingrequests.display();
  cout<<"Pending count: "<<pendingrequests.size()<<endl;
  break;
}

case 4:{
  completedvisits.display();
  cout<<"Completed count: "<<completedvisits.size()<<endl;
  break;
}
  
case 5:{
 request r;
if(completedvisits.pop(r)){
cout<<"Successfully removed last completed visit"<<endl;
cout<<"Id:"<<r.id<<" | Customer"<<r.customername<<" | Service:"<<r.servicetype<<endl;
  }else{
  cout<<"No history to remove."<<endl;
  }
  break;
}
  
case 6:{
if(completedvisits.isempty()){
cout<<"There is no history"<<endl;
  }else{
request r=completedvisits.peek();
cout<<"--last completed visit--"<<endl;
cout<<"Id:"<<r.id<<" | Customer:"<<r.customername<<" | Service:"<<r.servicetype<<endl;
}
break;
}
  
case 7:{
if(pendingrequests.isempty()){
cout<<"No pending requests"<<endl;
 }else{
request r=pendingrequests.peek();
cout<<"--next pending request--"<<endl;
cout<<"Id:"<<r.id<<"\nCustomer:"<<r.customername<<"\nService:"<<r.servicetype<<endl;
  }
break;
}

case 8:{
int id;
string name;
int status;

cout<<"Enter Staff ID: ";
cin>>id;
if(id<=0){
 cout<<"Staff ID must be positive"<<endl;
  break;
  }

  cout<<"Enter Staff name: ";
  getline(cin>>ws,name);
  
 if(name.empty()){
    cout<<"Staff name cannot be empty"<<endl;
    break;
  }
  
  cout<<"Available?(1=yes,0=no):";
  cin>>status;
  
  if(status!=0 && status!=1){
  cout<<"Status must be 1 or 0"<<endl;
  break;
  }
  staff.addstaff(id,name,status==1);
  break;
}
  
case 9:{
int id;
cout<<"Enter Staff ID to delete: ";
cin>>id;
staff.deletestaff(id);
  break;
}
  
case 10:{
int id;
cout<<"Enter Staff ID to search: ";
cin>>id;
staff.searchstaff(id);
break;
}
  
case 11:{
   staff.display();
  break;
}
  
case 12:{
staffnode* worker=staff.findAvailableWorker();
if(worker!=nullptr){
  cout<<endl<<"Available Worker Found"<<endl;
  cout<<"ID: "<<worker->data.id<<endl;
  cout<<"Name: "<<worker->data.name<<endl; 
  }
  else{
    cout<<"No available Workers"<<endl;
  }
  break;
}
  
case 13:{
int id;
cout<<"Enter Staff ID: ";
cin>>id;
staff.makebusy(id);
break;
}
  
case 14:{
int id;
cout<<"Enter Staff ID: ";
cin>>id;
staff.makeavailable(id);
break;
}
  
case 15:{
int id;
cout<<"Enter Request ID: ";
cin>>id;
requesttree.searchrequest(id);
break;
}

case 16:{
int id;
cout<<"Enter Request ID to delete: ";
cin>>id;
requesttree.deleterequest(id);
break;
}

case 17:{
int tc;
cout<<endl<<"Choose display form"<<endl;
cout<<"1.inorder traversal"<<endl;
cout<<"2.preorder traversal"<<endl;
cout<<"3.postorder traversal"<<endl;
cout<<"Enter your choice: "<<endl;
cin>>tc;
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
