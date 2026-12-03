#pragma once

#include "services/LibraryEngine.h"

enum class Role {
    NONE,
    LIBRARIAN,
    STUDENT
};

// TODO(KEN, W5): console menu & role navigation loop
void runMenu(AppContext& ctx);
