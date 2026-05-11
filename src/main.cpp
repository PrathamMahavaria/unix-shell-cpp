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
   if(s=="exit"){
    gay=false;
   }

   else{
    if(s[0]=='e'&&s[1]=='c'&&s[2]=='h'&&s[3]=='o'){
      for(int i=5;i<s.size();i++){
        cout<<s[i];
      }
      cout<<"\n";
    }
    else{
      cout<<s<<": command not found\n";
    }

   }
   
  }


}
