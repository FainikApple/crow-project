#include "crow.h"
#include <iostream>
#include <map>
#include <crow/json.h>
using namespace std;
//#include "crow_all.h"

vector <string> messages_test;

string returning(map <string, string> mapik, string slovo){
    return mapik[slovo];
}

string send_messages(){
    string message;
    cin >> message;
    messages_test.push_back(message);
    return "all_sent";
}

/*string get_messages(){
    //string line = "\n";
    //for (int i = 0; i < messages_test.size(); i++){
        //line = line + messages_test[i] + " ";
    //}
    //crow::json::wvalue x = messages_test;
    //return x;
}
*/
int main()
{
    int a = 0;
    string mes = "";
    string element;
    map <string, string> elements;
    elements["1"] = "burger";
    elements["2"] = "lemons";
    elements["3"] = "pancake";
    elements["4"] = "comically_large_if_else_stack";
    crow::SimpleApp app; //define your crow application

    //define your endpoint at the root directory
    //CROW_ROUTE(app, "/<string>")([messages_test](string message){
        //send_messages(message, messages_test);
        //return get_messages(messages_test);
    //});
    while (a < 10) {
        send_messages();
        a++;
    }

    CROW_ROUTE(app, "/send_messages")
    ([]()
    {
        return send_messages();
    });

    CROW_ROUTE(app, "/get_messages")
    ([]()
    {
        string line = "\n";
        for (int i = 0; i < messages_test.size(); i++){
            line = line + messages_test[i] + " ";
        }
        crow::json::wvalue::list(messages_test);
        crow::json::wvalue x = crow::json::wvalue::list(messages_test);
        return x;
    });

    //set the port, set the app to run on multiple threads, and run the app
    app.bindaddr("127.0.0.1");
    app.port(8086).multithreaded().run();
}

