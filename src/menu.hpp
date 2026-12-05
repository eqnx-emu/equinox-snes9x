#pragma once

enum class MenuItem { Continue, SaveState, LoadState, Restart, Video, Exit };
enum class MenuAction { None, Close, SaveState, LoadState, ChangeSlot, Restart, OpenVideo, Exit };

// In-game menu state. Left and right on the two state items change the slot they act on.
class Menu {
public:
    bool isOpen() const { return open_; }
    void open();
    void close() { open_ = false; }
    // Of the current slot, 1 to kStateSlots.
    void setHasState(bool has) { hasState_ = has; }
    bool hasState() const { return hasState_; }
    void setSlot(int slot) { slot_ = slot; }
    int slot() const { return slot_; }
    // The selected item loses something: it acts on the second press.
    void ask() { asking_ = true; }
    bool asking() const { return asking_; }
    MenuItem selected() const { return sel_; }

    MenuAction up();
    MenuAction down();
    MenuAction change(int dir);  // left -1, right 1
    MenuAction confirm();
    MenuAction back();  // same as Close

private:
    void move(int dir);
    bool open_ = false;
    bool hasState_ = false;
    bool asking_ = false;
    int slot_ = 1;
    MenuItem sel_ = MenuItem::Continue;
};
