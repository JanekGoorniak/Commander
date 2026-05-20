#include <cstdio>
#include <iostream>
#include <string>
#include <map>

using namespace std;

bool run = true;

class commander
{
    map<string, void (*)(string args)> commands;
public:
    commander();
    void addCommand(string command, void(*function)(string args));
    void execute(string command, string args);
    void readCommand();
};

commander::commander()
{
    this->commands = map<string, void(*)(string args)>();
}

void commander::addCommand(string command, void(*function)(string args))
{
    this->commands.insert({command, function});
}

void commander::execute(string command, string args)
{
    commands[command](args);
}

void commander::readCommand()
{
    char command[256];
    string args;
    printf("> ");
    scanf("%255s ", command);
    getline(cin, args);
    this->execute(command, args);
}

void quit(string args)
{
    run = false;
}

void echo(string args)
{
    cout<<args<<"\n";
}

int main()
{
    commander commander;
    commander.addCommand("quit", (*quit));
    commander.addCommand("echo", (*echo));
    while(run)
    {
        commander.readCommand();
    }
    return 0;
}