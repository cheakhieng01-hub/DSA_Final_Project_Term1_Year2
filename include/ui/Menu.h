#pragma once

#include "services/LibraryEngine.h"

enum class Role {
    NONE,
    LIBRARIAN,
    STUDENT
};

void runMenu(AppContext& ctx);
