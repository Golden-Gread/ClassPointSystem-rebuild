#ifndef FILEPROCESS_H_INCLUDED
#define FILEPROCESS_H_INCLUDED

#include<vector>
#include<fstream>
#include<string>
#include<chrono>
#include<filesystem>

using namespace std;

namespace fs = std::filesystem;

inline std::string getTime() {
    std::time_t t = std::time(nullptr);
    std::tm* tm = std::localtime(&t);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
    return std::string(buf);
}

class LogOutput{
private:
    ofstream Logfile;
    string filePath="./temp/LogData.log";
    fs::path fp="./temp";
public:
    void writeLog_str(string words);
    void ProcessStop();
    //void writeLog_normal(string )
    LogOutput(string filepath="./temp/LogData.log"):
        filePath(filepath)
        {
            Logfile.open(filePath,std::ios::out | std::ios::app);
            while(!Logfile)
            {
                fs::create_directory(fp);
                Logfile.clear();
                Logfile.open(filePath,std::ios::out | std::ios::app);
            }
            writeLog_str("---------------"+getTime()+"-------------------\n");
        }
};

void LogOutput::writeLog_str(string words){
    Logfile<<words<<endl;
}


void LogOutput::ProcessStop(){
    writeLog_str("-------------------------------------\n\n");
    Logfile.close();

}



class ConfitLoading{
};

#endif // FILEPROCESS_H_INCLUDED

