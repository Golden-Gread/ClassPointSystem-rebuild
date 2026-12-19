#ifndef BASICCLASS_H_INCLUDED
#define BASICCLASS_H_INCLUDED





#include<vector>
#include<fstream>
#include<string>
#include<chrono>
#include "./FileProcess.h"


using namespace std::chrono;
using namespace std;








//---------------------Record Imformation Class------------------------
class RecordImfo{

private:
    string recordTime;
    string name;
    int changeVal;
    string extraImformation;
public:
    RecordImfo(string Name,int ChangeVal,string ExImfo=""):
        name(Name),
        changeVal(ChangeVal),
        extraImformation(ExImfo)
        {
            recordTime=getTime();
        }

    RecordImfo(string Name,int ChangeVal,string Time,string ExImfo=""):
        name(Name),
        changeVal(ChangeVal),
        extraImformation(ExImfo),
        recordTime(Time)
        {}


    std::vector<std::string> getData();
    std::string save_as_string(string outputMode);
    RecordImfo load_from_string(string str);

};

std::vector<std::string> RecordImfo::getData(){
    return {recordTime,name,to_string(changeVal),extraImformation};
}

string RecordImfo::save_as_string(string outputMode="Normal"){
    if(outputMode=="Normal") return recordTime+"|"+name+"|"+to_string(changeVal)+"|"+extraImformation;
    else if(outputMode=="Debug") return recordTime+" "+name+" "+to_string(changeVal)+"分 备注:"+extraImformation;
}

RecordImfo RecordImfo::load_from_string(string str){
    string tmp="";
    vector<string> imfomations;
    for(char ch:str){
        if(ch=='|'){
            imfomations.push_back(tmp);
            tmp.clear();
        }
        else{
            tmp+=ch;
        }
    }

    return RecordImfo(imfomations[1],stoi(imfomations[2]),imfomations[3],imfomations[0]);

}
//----------------------------------------------------------------------



//----------------------Point Imformation Class-------------------------
class Point{
    private:
        int soccer;
        string name;
    public:
        string getName();
        int getSoccer();

};
//----------------------------------------------------------------------

#endif // BASICCLASS_H_INCLUDED
