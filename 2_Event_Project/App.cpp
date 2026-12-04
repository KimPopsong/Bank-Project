#include "App.h"

////////////////////////////////////////////////////////////////

using namespace Idis;

App::App()
    : _cameras()
    , _eventManager()
    , _recorder()
    , _alarm()
    , _display()
{
}

void App::run()
{
}

void App::receiveEvent(const Event& event)
{
    _eventManager.emit(event); // TODO
}


// <EOF>

