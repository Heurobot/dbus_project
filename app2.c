#include"app2.h"

static void *app2_signal_handle(void *user_data)
{
    DBusMessage *msg;
    DBusMessageIter arg;

    char *sigvalue;

    DBusConnection *p_connection = (DBusConnection *)user_data;
    /*
     * 在循环中阻塞监听，直到有消息或者发生错误，
     * 试图自己的连接中获取这个信号。
     * 所以获取后去检查一下这个消息是否我们期望的信号，并获取内容。我们也可以通过这个方式来获取method call消息。
     */
    while (1)
    {
        dbus_connection_read_write(p_connection, 0); // 阻塞方式 阻塞直到有消息或者发生错误
        msg = dbus_connection_pop_message(p_connection);
        if (msg == NULL)
        {
            sleep(1);
            continue;
        }

        if (dbus_message_is_signal(msg, _APP1_OBJECT_1_INTERFACE_1, "signal_test_1_1") ||
            dbus_message_is_signal(msg, _APP1_OBJECT_1_INTERFACE_2, "signal_test_1_2") //||
            //dbus_message_is_signal(msg, _APP1_OBJECT_2_INTERFACE_1, "signal_test_2_1") ||
            //dbus_message_is_signal(msg, _APP1_OBJECT_2_INTERFACE_2, "signal_test_2_2")
            )
        {
            /*
             *  接收信号相关 app2 获取自己关心的信号，并取得信号的内容存放在sigvalue里面
             */
            if (!dbus_message_iter_init(msg, &arg))
                fprintf(stderr, "MessageHas no Param");
            else if (dbus_message_iter_get_arg_type(&arg) != DBUS_TYPE_STRING)
                fprintf(stderr, "Param isnot string");
            else
                dbus_message_iter_get_basic(&arg, &sigvalue); // 真正得到消息的地方

            printf("Got Singal withvalue : %s\n", sigvalue);
        }
        else if (dbus_message_is_method_call(msg, _APP2_OBJECT_1_INTERFACE_1, "method_test_1_1"))
        { // 同理，如果有多个方法，就在此处增加即可
            /*
             *  接收方法相关 我们这里面先比较了接口名字和方法名字，实际上应当现比较路径
             */

            // if (strcmp(dbus_message_get_path(msg), _APP2_OBJECT_1) == 0)
            //     app2_method_call_test_1_1(msg, p_connection);
        }
        dbus_message_unref(msg);
    } // End of while
    return 0;
}

int main()
{
    static DBusConnection *_p_dbus_connect = NULL;
    _p_dbus_connect = dbus_hal_get_dbus_connect(_APP2_ADDRESS_BUS_NAME);
    /*
     *  该函数会创建个线程　钩子函数为　signal_test_1_1_handle，在这个处理函数里面接收消息并处理
     */
    dbus_hal_rev_signal(_p_dbus_connect,
                        _APP1_OBJECT_1_INTERFACE_1,
                        "signal_test_1_1");
    pthread_t id;
    if (pthread_create(&id, NULL, app2_signal_handle, _p_dbus_connect))
    {
        printf("pthread_create  error in dbus_hal_rev_signal\r\n");
    }

    while(1)
    {
        
    }

    return 0;
}