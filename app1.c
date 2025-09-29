
#include "app1.h"





int main()
{
    static DBusConnection* _p_dbus_connect = NULL;
_p_dbus_connect = dbus_hal_get_dbus_connect(_APP1_ADDRESS_BUS_NAME);
dbus_hal_send_signal(_p_dbus_connect,
                      _APP1_OBJECT_1,
                      _APP1_OBJECT_1_INTERFACE_1,
                      "signal_test_1_1",
                      "hello I am app1 object1 interface1 signal");

    return 0;
}

