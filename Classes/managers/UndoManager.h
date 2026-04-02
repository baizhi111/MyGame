#ifndef __UNDO_MANAGER_H__
#define __UNDO_MANAGER_H__

#include "models/UndoModel.h"

#include <vector>

class UndoManager
{
public:
    void push(const UndoModel& record);
    bool pop(UndoModel& out);
    bool empty() const;

private:
    std::vector<UndoModel> _stack;
};

#endif

