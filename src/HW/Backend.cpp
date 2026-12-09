#include "Backend.hpp"

bool Backend::ExecuteCommands(String Command, float Value, String SValue) {
    if (Command == "DevType") {
        return true;
    }
    else if (Command == "InitD") {
        return true;
    }
    else {return false;}

    return true;}