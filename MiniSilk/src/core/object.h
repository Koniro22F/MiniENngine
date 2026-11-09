#pragma once
#include <string>
#include <typeinfo>

namespace mini
{
    class Object
    {
        public:
        Object()
        {
            number++;
            name = std::string(typeid(*this).name()).substr(6)+"_"+std::to_string(number);
        }
        virtual ~Object()
        {
            number--;
        }
        virtual void beginPlay()            {}
        virtual void update(float /*dt*/)   {}
        virtual void endPlay()              {}
        const std::string& getName()    const
        {
            return name;
        }
        void setName(const std::string& n)
        {
            name = n;
        }
        static int GetAliveCount()
        {
            return number;
        }

        private:
        static int number;
        std::string name;
    };
}