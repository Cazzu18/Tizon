#include "Resource.h"

bool Resource::Load() {
    loaded = doLoad();
    return loaded;
}

void Resource::Unload() {
    doUnload();
    loaded = false;
}