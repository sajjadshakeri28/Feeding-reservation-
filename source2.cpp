#include <iostream>
#include "include/json.hpp"
#include <fstream> 

using json = nlohmann::json;
using namespace std;

class Person {
    string name;
    int id , age;
    public:
        string getName()const{return name;}
        int getId()const{return id;}
        int getAge()const{return age;}
        void setName(string n){this->name = n;}
        void setAge(int a){this->age = a;}
        void setId(int i){this->id = i;}
        Person(string n , int i , int a){
            this->name = n;
            this->id = i;
            this->age = a;
        };
        void print(){
            cout << this->getName() << " " << this->getAge()  << endl;
        }
};
namespace nlohmann
{
    template <>
    struct adl_serializer<Person>
    {
        static void to_json(json &j , const Person &p){
              j = {
                {"name", p.getName()},
                {"age" , p.getAge()},
                {"id", p.getId()}
              } ; 
        }
        static void from_json(const json &j, Person &p){
            p.setName(j.at("name").get<string>());
            p.setAge(j.at("age").get<int>());
            p.setId(j.at("id").get<int>());
        }
    };
}

int main(){
    // Person p("sajjad", 0 , 20);
    // json j = p;
    // ofstream file("output.json");
    // file << j;
    // file.close();

    Person p("ali", 24355 , 26);
    ifstream file("output.json");
    json j = json::parse(file);
    j.get_to(p);
    file.close();
    p.print();

    return 0;












    //json j;
    // cout << j["nama"] << endl;
    // cout << j["family"];
    // ofstream file("output.json");
    // ifstream file("output.json");
    // j = json::parse(file);
    // file.close();
    //  file << j;
    // cout << j.contains("name");
    // cout << "hello " << j["name"].get<string>() << " " << j["family"].get<string>() << endl;
    // file.close();
    // return 0;
}