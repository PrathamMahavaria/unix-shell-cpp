#include <iostream>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sstream>
#include <vector>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
using namespace std;

void launch(char **args,
            bool redirectStdout,
            string outfile,
            bool appendStdout,
            bool redirectStderr,
            string errfile,
            bool appendStderr) {

    pid_t pid = fork();

    if (pid == 0) {

        // stdout redirect
        if (redirectStdout) {

            int flags = O_WRONLY | O_CREAT;

            if (appendStdout)
                flags |= O_APPEND;
            else
                flags |= O_TRUNC;

            int fd = open(outfile.c_str(), flags, 0644);

            if (fd < 0) {
                perror("open");
                exit(1);
            }

            dup2(fd, STDOUT_FILENO);

            close(fd);
        }

        // stderr redirect
        if (redirectStderr) {

            int flags = O_WRONLY | O_CREAT;

            if (appendStdout)
                flags |= O_APPEND;
            else
                flags |= O_TRUNC;

            int fd = open(outfile.c_str(), flags, 0644);

            if (fd < 0) {
                perror("open");
                exit(1);
            }

            dup2(fd, STDERR_FILENO);

            close(fd);
        }

        execvp(args[0], args);

        perror(args[0]);
        exit(1);

    } else if (pid < 0) {

        perror("fork");

    } else {

        int status;
        waitpid(pid, &status, 0);
    }
}
bool checkIfExec(string cmd){
const char* pathEnv = getenv("PATH");
            if (!pathEnv) {
                cout << cmd << ": not found" << endl;
                return false;
            }

            string pathStr = pathEnv;
            stringstream ss(pathStr);
            string dir;
            bool found = false;

            while (getline(ss, dir, ':')) {
                string fullPath = dir + "/" + cmd;
                if (access(fullPath.c_str(), X_OK) == 0) {
                    return true;
                    found = true;
                    break;
                }
            }

            if (!found)
                cout << cmd << ": not found" << endl;

            return false;
}

void builtin_pwd() {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    cout << cwd << endl;
}



int main(int argc,char **argv) {
    cout << unitbuf;
    cerr << unitbuf;

    while (true) {
        cout << "$ ";
        string line;
        getline(cin,line);
        vector<string> parts;
        bool redirectStderr = false;
        string errfile;
        bool redirectStdout = false;
        bool appendStdout = false;
        bool appendStderr = false;
        string outfile;
        vector<string> cleanParts;

        
        string current = "";
        bool inSingleQuote = false;
        bool isDoubleQuote = false;
        bool hash=false;
        for (int i = 0; i < line.size(); i++) {

            char c = line[i];

            // inside single quotes
            if (inSingleQuote) {

                if (c == '\'') {
                    inSingleQuote = false;
                }
                else {
                    current += c;
                }

                continue;
            }

            // inside double quotes
            if (isDoubleQuote) {

                if (c == '"') {
                    isDoubleQuote = false;
                }
                else if (c == '\\' && i + 1 < line.size()) {

                    current += line[i + 1];
                    i++;
                }
                else {
                    current += c;
                }

                continue;
            }

            // entering quotes
            if (c == '\'') {
                inSingleQuote = true;
                continue;
            }

            if (c == '"') {
                isDoubleQuote = true;
                continue;
            }

            // backslash escaping
            if (c == '\\' && i + 1 < line.size()) {

                current += line[i + 1];
                i++;
                continue;
            }

            // token split
            if (c == ' ') {

                if (!current.empty()) {
                    parts.push_back(current);
                    current = "";
                }

                continue;
            }

            current += c;
        }

        if (!current.empty()) {
            parts.push_back(current);
        }


        for (int i = 0; i < parts.size(); i++) {

    if (parts[i] == ">" || parts[i] == "1>") {

        redirectStdout = true;
        appendStdout = false;
        outfile = parts[i + 1];
        break;
    }

    if (parts[i] == ">>" || parts[i] == "1>>") {

        redirectStdout = true;
        appendStdout = true;
        outfile = parts[i + 1];
        break;
    }

    if (parts[i] == "2>>") {

        redirectStderr = true;
        appendStderr = true;
        errfile = parts[i + 1];
        break;
    }
    if (parts[i] == "2>") {

        redirectStderr = true;
        appendStderr = false;
        errfile = parts[i + 1];
        break;
    }

    cleanParts.push_back(parts[i]);
}

        if (redirectStdout || redirectStderr) {
            parts = cleanParts;
        }
        if (parts.empty()) {
            continue;
        }
        string cmd = parts[0];

        // --------------------------
        // Built-in: exit
        // --------------------------
        if (cmd == "exit") {
            return 0;
        }

        


        // pwd
        else if(cmd=="pwd"){
            builtin_pwd();
            continue;
        }


        if (parts[0] == "cd") {
            const char* path;

            if (parts.size() == 1) {
                path = getenv("HOME");
                if (!path) {
                    cout << "cd: HOME not set\n";
                    continue;
                }
            }
            
            else if (parts.size()==2&&parts[1]=="~"){
                path = getenv("HOME");
                if (!path) {
                    cout << "cd: HOME not set\n";
                    continue;
                }
            }
            else {
                path = parts[1].c_str();
            }

            
            
                if (chdir(path) != 0) {
                cout << "cd: " << path << ": No such file or directory\n";
            

            continue;
            }
            continue;
            
        }




        // --------------------------
        // Built-in: type
        // --------------------------
        if (cmd == "type" && parts.size() >= 2) {
            string target = parts[1];

            // Check if it's a builtin
            if (target == "exit" || target == "echo" || target == "type"|| target=="pwd") {
                cout << target << " is a shell builtin" << endl;
                continue;
            }

            // Otherwise, check PATH
            const char* pathEnv = getenv("PATH");
            if (!pathEnv) {
                cout << target << ": not found" << endl;
                continue;
            }

            string pathStr = pathEnv;
            stringstream ss(pathStr);
            string dir;
            bool found = false;

            while (getline(ss, dir, ':')) {
                string fullPath = dir + "/" + target;
                if (access(fullPath.c_str(), X_OK) == 0) {
                    cout << target << " is " << fullPath << endl;
                    found = true;
                    break;
                }
            }

            if (!found)
                cout << target << ": not found" << endl;;

            continue;
        }

        // --------------------------
        // External command
        // --------------------------
        if(!checkIfExec(cmd)){continue;};
        vector<char*> args;
        for (auto &p : parts)
        args.push_back(const_cast<char*>(p.c_str()));args.push_back(nullptr);

        launch(args.data(),
        redirectStdout,
        outfile,
        appendStdout,
        redirectStderr,
        errfile,
        appendStderr);
    }
}