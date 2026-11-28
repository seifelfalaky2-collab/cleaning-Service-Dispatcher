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


