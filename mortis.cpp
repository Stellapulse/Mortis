#include<unistd.h>
#include<iostream>
#include<sys/wait.h>
#include<vector>
#include<cstdlib>
#include<chrono>
#include<fstream>
#include<sstream>
using namespace std;

class ProcSnapshot {
   public:
   string vmRSS;
   string state;
   string threads;
   std::chrono::system_clock::time_point timestamp;
};

class Obituary {
   public:
   pid_t pid;
   string executable;

   bool exitedNormally;
   int exitCode;
   int terminatingSignal;

   //timing
   std::chrono::system_clock::time_point startTime;
   std::chrono::system_clock::time_point endTime;

   std::chrono::steady_clock::time_point startSteady;
   std::chrono::steady_clock::time_point endSteady;
      

   std::vector<ProcSnapshot> history; //start reading at every 50 ms

   ProcSnapshot lastKnownState() const {
     if (history.size() >= 2) {
        return history[history.size() - 2];   // second-last
    }
    else return history.empty() ? ProcSnapshot{} : history.back();

   }


};

class processMonitor {
   
   private:
     Obituary obituary;
   public:
      
    
      bool launch(char* argv[]);
      ProcSnapshot readSnapshot();
      void monitor();
      void generateReport();
     

    
};
ProcSnapshot processMonitor:: readSnapshot(){
   string path = "/proc/" + std::to_string(obituary.pid) + "/status";

   ProcSnapshot snap;
   ifstream file;

    file.open(path);
    if(!file){
        cerr<<"Error opening "<<path<<endl;
        return {};
    }

    string line;
    while(getline(file,line)){
        size_t delimeterPos = line.find(':');
        if(delimeterPos != string::npos){
            string key = line.substr(0,delimeterPos);
            string remainder = line.substr(delimeterPos+1);

            // Remove leading whitespace from the remainder
            remainder.erase(0,remainder.find_first_not_of(" \t"));
            if(key == "State"){
                  snap.state = remainder;
               }
               else if(key == "VmRSS"){
                  snap.vmRSS = remainder;
               }
               else if(key == "Threads"){
                  snap.threads = remainder;
            }
            
         }
      }
     
    snap.timestamp = std::chrono::system_clock::now();

   return snap;

}
void processMonitor::generateReport() {
    ofstream reportFile("report.txt", ios::out | ios::app);
    if (!reportFile) {
        cerr << "Error opening report file: report.txt" << endl;
        return;
    }
    
    auto start_time_t = chrono::system_clock::to_time_t(obituary.startTime);
    auto end_time_t = chrono::system_clock::to_time_t(obituary.endTime);
    auto snap = obituary.lastKnownState();
    auto snapshot_time_t = chrono::system_clock::to_time_t(snap.timestamp);

    reportFile << "===== Obituary Report =====" << endl;
    reportFile << "Executable: " << obituary.executable << endl;
    reportFile << "PID: " << obituary.pid << endl;
    reportFile << "Started at: " << std::ctime(&start_time_t);
    reportFile << "Ended at: " << std::ctime(&end_time_t);
    reportFile << "----------------------------" << endl;
    reportFile << "Last known state (before death):" << endl;
    reportFile << "  Timestamp: " << std::ctime(&snapshot_time_t);
    reportFile << "  State: " << snap.state << endl;
    reportFile << "  VmRSS: " << snap.vmRSS << endl;
    reportFile << "  Threads: " << snap.threads << endl;
    reportFile << "----------------------------" << endl;
    if (obituary.exitedNormally) {
        reportFile << "Exited normally with code: " << obituary.exitCode << endl;
    } else {
        reportFile << "Terminated by signal: " << obituary.terminatingSignal << endl;
    }
    reportFile << "============================" << endl << endl;

    reportFile.close();
}

void processMonitor::monitor()
{
    int status;

    while (true)
    {
        ProcSnapshot snap = readSnapshot();

        if (!snap.state.empty())
            obituary.history.push_back(snap);

        pid_t result = waitpid(obituary.pid, &status, WNOHANG);

        if (result == obituary.pid)
            break;

        if (result == -1)
        {
            perror("waitpid");
            return;
        }

        usleep(50000);
    }

    obituary.endTime = chrono::system_clock::now();
    obituary.endSteady = chrono::steady_clock::now();

    obituary.exitedNormally = WIFEXITED(status);

    if (WIFEXITED(status))
        obituary.exitCode = WEXITSTATUS(status);

    if (WIFSIGNALED(status))
        obituary.terminatingSignal = WTERMSIG(status);

    generateReport();
}


bool processMonitor::launch(char* argv[]){
   obituary.executable = argv[0];  

   obituary.startTime = std::chrono::system_clock::now();
   obituary.startSteady = std::chrono::steady_clock::now();
   obituary.pid = fork();
   if(obituary.pid<0){
      perror("Fork failed");
      return false;
   }
   if(obituary.pid == 0){
      execvp(argv[0], argv);

      perror("Exec failed");
      exit(EXIT_FAILURE);
   }
  
 return true;

  
}
int main(int argc, char* argv[]){

   processMonitor monitor;
   
    if (!monitor.launch(&argv[1]))
        return 1;

    monitor.monitor();


   return 0;
}