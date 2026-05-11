#include <iostream>
#include <string>
#include<vector>
using namespace std;

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // TODO: Uncomment the code below to pass the first stage
  bool gay=true;
  while(gay){
     cout << "$ ";
   string s;
   getline(cin,s);
   cout<<s<<": command not found\n";
   
  }


}
