----------------------------------------
-- function prototype: void set_event_mode(int mode);
-- comment: set the send_event function use event function or windows message
-- mode: mode::FUNC is using event function
--       mode::WM is sending windows message to simulate input event
----------------------------------------
set_event_mode(mode::FUNC);

----------------------------------------
-- function prototype: void send_event(int event_type, int value, int action, int duration);
-- comment: for key event, the event type have to event::KEY
-- arg0: event::KEY (in this case), send key event
-- arg1: virtual key value
-- arg2: action for key event
--       action::DOWN: key down
--       action::UP: key up
--       action::CLICK: key press
-- arg3: action druation in (mini seconds)
----------------------------------------
send_event(event::EVENT_KEY, key::VK_0, action::ACTION_DOWN, 30);
