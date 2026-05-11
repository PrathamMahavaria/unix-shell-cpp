#include <iostream>
#include <string>
#include<vector>
#include <unistd.h> 
#include <filesystem>
#include<sstream>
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



   //exit
   if(s=="exit"){
    gay=false;
   }



   // echo
   else{
    if(s[0]=='e'&&s[1]=='c'&&s[2]=='h'&&s[3]=='o'){
      for(int i=5;i<s.size();i++){
        cout<<s[i];
      }
      cout<<"\n";
    }



    // type 
    else if(s[0]=='t'&&s[1]=='y'&&s[2]=='p'&&s[3]=='e'){
      if(s.size()==9){
        string k;
        for(int i=5;i<=8;i++){
          k.push_back(s[i]);
        }
        if(k=="echo"||k=="type"||k=="exit"){
          cout<<k<<" is a shell builtin\n";
        }
        else{
          bool found=false;
          string pathenv=getenv("PATH");
          stringstream ss(pathenv);
          string dir;
          while(getline(ss,dir,':')){
            string pathmaking=dir+"/"+k;
            if (access(pathmaking.c_str(), X_OK) == 0) {
                cout << k << " is " << pathmaking << endl;
                found = true;
                break;
            }
            
          }
          if (!found) {
              cout << k << ": not found" << endl;
          }
        }
      }
      else{
        string k;
          for(int i=5;i<s.size();i++){
            k.push_back(s[i]);
          }
          
          bool found=false;
          string pathenv=getenv("PATH");
          stringstream ss(pathenv);
          string dir;
          while(getline(ss,dir,':')){
            string pathmaking=dir+"/"+k;
            if (access(pathmaking.c_str(), X_OK) == 0) {
                cout << k << " is " << pathmaking << endl;
                found = true;
                break;
            }
            
          }
          if (!found) {
              cout << k << ": not found" << endl;
          }
        
      }
    }
    else{
      int a=1;
      for(int i=0;i<s.size();i++){
        if(s[i]==' '){
          a++;
        }
      }
      cout<<"Program was passed "<<a<<" args (including program name).\n";
    }

   }
   
  }


}
