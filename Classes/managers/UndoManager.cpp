#include "managers/UndoManager.h"

void UndoManager::push(const UndoModel& record)
{
    _stack.push_back(record);
}

bool UndoManager::pop(UndoModel& out)
{
    if (_stack.empty())
    {
        return false;
    }

    out = _stack.back();
    _stack.pop_back();
    return true;
}

bool UndoManager::empty() const
{
    return _stack.empty();
}


