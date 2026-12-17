----------------------------------------
-- function prototype: void set_event_mode(int mode);
-- comment: set the send_event function use event function or windows message
-- mode: mode::FUNC is using event function
--       mode::WM is sending windows message to simulate input event
----------------------------------------
set_event_mode(mode::FUNC);

----------------------------------------
-- function prototype: void send_event(int event_type, int x, int y, int action, int duration);
-- comment: for mouse event, the event type have to event::MOUSE
-- arg0: event::MOUSE (in this case), send mouse event
-- arg1: x position
-- arg2: y position
-- arg3: action for mouse event
--       action::DOWN: mouse left button down
--       action::UP: mouse left button up
--       action::CLICK: mouse left button click
--       action::RDOWN: mouse right button down
--       action::RUP: mouse right button up
--       action::RCLICK: mouse right button click
--       action::MOVE: move mouse cursor to x, y position
-- arg4: action druation in (mini seconds)
----------------------------------------
send_event(event::MOUSE, 110, 50, action::MOVE, 30);
