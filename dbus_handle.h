#ifndef DBUS_HANDLE_H
#define DBUS_HANDLE_H

#include <dbus/dbus.h>
#include <stdio.h>
#include <stdlib.h>
#include<string.h>

#define _APP2_ADDRESS_BUS_NAME ((char *)"com.app2")
#define _APP2_OBJECT_1 ((char *)"/com/app2/object1")
#define _APP2_OBJECT_1_INTERFACE_1 ((char *)"org.app2.object1.interface1")
#define _APP2_OBJECT_1_INTERFACE_2 ((char *)"org.app2.object1.interface2")
#define _APP1_ADDRESS_BUS_NAME ((char *)"com.app1")
#define _APP1_OBJECT_1 ((char *)"/com/app1/object1")
#define _APP1_OBJECT_1_INTERFACE_1 ((char *)"org.app1.object1.interface1")
#define _APP1_OBJECT_1_INTERFACE_2 ((char *)"org.app1.object1.interface2")

int dbus_hal_send_signal(DBusConnection *p_connection, char *p_object, char *p_interface, char *p_signal_name, char *p_signal_value);
DBusConnection *dbus_hal_get_dbus_connect(char *p_bus_name);
void dbus_hal_rev_signal(DBusConnection *p_connection,
                         char *p_listen_interface,
                         char *p_listen_signal_name);

#endif