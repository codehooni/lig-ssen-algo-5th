#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Server {
private:
    string naming;
    int number;
    string originName;
    int index;
    
public:
    Server(string& file,int idx) : number(0), originName(file), index(idx)  {
        
        int i=0;
        //Head부분 tolower 기억이안나 그냥 구현했음
        while(i<file.size() && !isdigit(file[i])){
            char c = file[i];
            
            if(c>='A' && c<='Z'){
                c = ('a'-'A')+c;
            }
            
            naming+= c;
            i++;
        }
        // 숫자 넣기
        int cnt=0;
        while(i<file.size() && isdigit(file[i]) && cnt<5){
            number = number * 10 + (file[i] - '0');
            i++;
            cnt++;
        }
        
    }
    
    
    const string& getOriginName(){
        return originName;
    }
    
    //문법보면서 설계
    bool operator < (const Server& other)const{
        
        if(naming != other.naming)return naming < other.naming;
            
        if(number != other.number) return number < other.number;
        
        return index<other.index;
    }

    
};


vector<string> solution(vector<string> files) {
    vector<string> answer;
    vector<Server> server;
    
    for(int i=0;i<files.size();i++){
        //객체를 전달하는 방법에서 임시 객체를 생성하는것보다 좋은방법이 없나 찾아봄
        //emplace_back이라는걸 사용하면 백터내에서 객체의 생성자에 값을 직접넣기때문에
        //따로 임시객체를 생성하지않을수있다고한다!
        server.emplace_back(files[i],i);
    }
    
    sort(server.begin(),server.end());
    
    for(auto& s:server){
        answer.push_back(s.getOriginName());
    }
    
    return answer;
}