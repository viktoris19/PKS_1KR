#ifndef COMMAND_HPP
#define COMMAND_HPP

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual std::string getName() const = 0;
};

class CommandInvoker {
private:
    std::vector<std::unique_ptr<Command>> history;
public:
    void executeCommand(std::unique_ptr<Command> cmd) {
        cmd->execute();
        history.push_back(std::move(cmd));
    }
};

#endif