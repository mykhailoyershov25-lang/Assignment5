#pragma once
#include "Environment.h"

class Repl {
private:
    Environment env;

public:
    void run();
};