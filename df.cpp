#include <bits/stdc++.h>
using namespace std;

//Divides string based on seperator
vector <string> divider(string s,char sep){
    string temp="";
    vector <string> res;

    for(int i=0;i<s.length();i++){
        if(s[i]==','){
            res.push_back(temp);
            temp="";
        }
        else{
            temp+=s[i];
        }
    }

    if(temp!="") res.push_back(temp);
    return res;
}



class Dataframe{

     public:
    unordered_map <string,int> head;
    vector<vector<string>> df;

   
    //Constructor
    Dataframe(string fptr,char sep){
        
        
        fstream file(fptr,ios::in);

        string line;
        vector <string> temp;


        while( getline(file,line) ){
            
            temp= divider(line,sep);

            //For hashing cols in O(1)
            if( head.size() ==0 ){
                for(int i=0;i<temp.size();i++){
                    head[temp[i]]=i;
                }
            }
            
            //Removing extra values if there is 
            else if( temp.size() >head.size() ){
                while(temp.size() > head.size()) temp.pop_back();
                df.push_back(temp); 
            }

            //Adding empty data in case of missing values
            else{
                while(temp.size() < head.size()) temp.push_back("");
                df.push_back(temp); 
            }
        }

    }

    
    //Print first 5 values
    void top(){
        for(auto i:head){
            cout<<i.first<<" ";
        }

        for(int i=0;i<5;i++){
            cout<<"\n";
            for(int j=0;j<df[0].size();j++){
                cout<<df[i][j]<<" ";
            }
        }

    }

    //Splitting the output from the input
    vector<string> outputSplit(string col, bool deletecol=false){

        vector <string> res;

        //In case given column doesn't exist
        if(!head.contains(col)){
            throw "Error: Dataframe:outputSplit Given column doesn't exist."  ;
        }
        else{
            int colindex= head[col];
        
            for(int i=0;i<df.size();i++){
                res.push_back(df[i][colindex]);
            }
            if(deletecol) deleteCol(col);
            
        }

        return res;
    }

    //removing column from data frame 
    void deleteCol(string col){

        if(!head.contains(col)){
            throw "Error: Dataframe:outputSplit Given column doesn't exist."  ;
        }
        else{
            int colindex= head[col];
            vector<vector<string>> tempdf;
            
            for(int i=0;i<df.size();i++){
                vector<string> temp;
                
                for(int j=0;j>df[i].size();j++){
                    if(j!=colindex){
                    temp.push_back(df[i][j]);
                    }
                }

                tempdf.push_back(temp); 
            }

            //Finalizing removal
            df=tempdf;
            head.erase(col);
            
        }

    }

    // Querying dataframe, returning new df according to query 
    Dataframe operator[](string s){

    }


};
