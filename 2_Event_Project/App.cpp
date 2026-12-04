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

bool App::init()
{
}

void App::cleanup()
{
}

void App::receiveEvent(Event event)
{
    _eventManager.receiveEvent(event);  // TODO
}


// <EOF>

