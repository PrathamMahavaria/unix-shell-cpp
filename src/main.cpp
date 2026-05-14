#include <iostream>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sstream>
#include <vector>
#include <unistd.h>
#include <fcntl.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <sys/wait.h>
#include <dirent.h>
#include <fstream>
#include <set>
using namespace std;
void launch(char **args,bool redirectStdout,string outfile,bool appendStdout,bool redirectStderr,string errfile,bool appendStderr) {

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

            if (appendStderr)
                flags |= O_APPEND;
            else
                flags |= O_TRUNC;

            int fd = open(errfile.c_str(), flags, 0644);

            if (fd < 0) {
                perror("open");
                exit(1);
            }

            dup2(fd, STDERR_FILENO);
            close(fd);
        }

        // execute command
        execvp(args[0], args);

        // only runs if execvp fails
        fprintf(stderr, "%s: command not found\n", args[0]);
        exit(1);
    }

    else if (pid < 0) {
        perror("fork");
    }

    else {
        int status;
        waitpid(pid, &status, 0);
    }
}


void builtin_pwd() {
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    cout << cwd << endl;
}
char* builtin_generator(const char* text, int state) {

    static vector<string> matches;
    static int index;

    if (state == 0) {

        matches.clear();
        index = 0;

        set<string> uniqueMatches;

        string prefix = text;

        // Builtins
        vector<string> builtins = {"echo", "exit"};

        for (auto &cmd : builtins) {

            if (cmd.find(prefix) == 0) {

                uniqueMatches.insert(cmd);
                matches.push_back(cmd);
            }
        }

        // PATH executables
        const char* pathEnv = getenv("PATH");

        if (pathEnv) {

            string pathStr = pathEnv;
            stringstream ss(pathStr);
            string dir;

            while (getline(ss, dir, ':')) {

                DIR* dp = opendir(dir.c_str());

                if (!dp)
                    continue;

                struct dirent* entry;

                while ((entry = readdir(dp)) != nullptr) {

                    string file = entry->d_name;

                    // prefix match
                    if (file.find(prefix) != 0)
                        continue;

                    string fullPath = dir + "/" + file;

                    // executable?
                    if (access(fullPath.c_str(), X_OK) == 0) {

                        if (uniqueMatches.insert(file).second) {
                            matches.push_back(file);
                        }
                    }
                }

                closedir(dp);
            }
        }
    }

    if (index < matches.size()) {
        return strdup(matches[index++].c_str());
    }

    return nullptr;
}

char** my_completion(const char* text, int start, int end) {
    rl_attempted_completion_over = 1;

    return rl_completion_matches(text, builtin_generator);
}

int main(int argc,char **argv) {
    cout << unitbuf;
    cerr << unitbuf;

    rl_attempted_completion_function = my_completion;

    vector<string>hist;
    int last_appended = 0;
    string histPath;

    const char* hf = getenv("HISTFILE");

    if (hf)
        histPath = hf;
    else
        histPath = ".myshell_history";
    
        
    ifstream fin(histPath);

    string s;

    while (getline(fin, s)) {

        if (s.empty())
            continue;

        hist.push_back(s);
        add_history(s.c_str());
    }    
    while (true) {
        
        char* input = readline("$ ");

        if (!input)
            break;



        string line = input;
        hist.push_back(line);
        if (!line.empty())
            add_history(input);

        free(input);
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
            ofstream fout(histPath);

            for (auto &x : hist) {
                fout << x << "\n";
            }
            return 0;
        }

        
        else if(cmd=="history"){
            if(parts.size()==1){
                for(int i=0;i<hist.size();i++){
                cout<<i+1<<" ";
                cout<<hist[i]<<"\n";
            }
            continue ;
            }
            else if (parts.size() >= 3 && parts[1] == "-r") {

                string filename = parts[2];

                ifstream fin(filename);

                if (!fin) {
                    cout << "cannot open file\n";
                    continue;
                }

                string s;

                while (getline(fin, s)) {

                    if (s.empty())
                        continue;

                    hist.push_back(s);
                }

                continue;
            }
            if (parts.size() >= 3 && parts[1] == "-a") {

                ofstream fout(parts[2], ios::app);

                if (!fout) {
                    cout << "cannot open file\n";
                    continue;
                }

                for (int i = last_appended; i < hist.size(); i++) {
                    fout << hist[i] << "\n";
                }
                last_appended = hist.size();

                continue;
            }
            else if (parts.size() >= 3 && parts[1] == "-w"){
                ofstream fout(parts[2]);
                for (auto &x : hist) {
                    fout << x << "\n";
                }
                continue ;
            }
            else{
                int n = stoi(parts[1]);

                int start = max(0, (int)hist.size() - n);

                for (int i = start; i < hist.size(); i++) {
                    cout << i + 1 << " " << hist[i] << "\n";
                }
            continue ;
            }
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
            if (target == "exit" || target == "echo" || target == "type"|| target=="pwd"|| target=="history") {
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
        
        vector<char*> args;
        for (auto &p : parts) {
            args.push_back(const_cast<char*>(p.c_str()));
        }

        args.push_back(nullptr);

        launch(args.data(),
        redirectStdout,
        outfile,
        appendStdout,
        redirectStderr,
        errfile,
        appendStderr);
    }
}