#pragma once
#include <cstddef>

class ComponentTypeIDSystem {
    private:
        inline static std::size_t nextTypeID = 0;
    public:
        template<typename T>
        static std::size_t GetTypeID() {
            static std::size_t typeID = nextTypeID++;
            return typeID;
        }
};