#ifndef _EVENT_MANAGER_H
#define _EVENT_MANAGER_H
////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include "Event.h"

////////////////////////////////////////////////////////////////

/**
 @namespace Idis

 아이디스 기본 네임스페이스.
 */

namespace Idis {

    class EventManager
    {

        /**
         @name 생성 및 소멸.
         */
        //@{
    public:
        /**
         기본 생성자.
         */
        EventManager();

        /**
         소멸자.
         */
        virtual ~EventManager();
        //@}

        /**
        @name 속성.
        */
        //@{
    private:
    public:
        int subscribe();
        void unsubscribe();
        void emit(const Event& event);
        //@}
    };

} // end of Idis

////////////////////////////////////////////////////////////////
#endif // _EVENT_MANAGER_H


// <EOF>

