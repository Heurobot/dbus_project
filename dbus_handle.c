#include"dbus_handle.h"

/*
 * 功能：发送一个信号
 * p_connection         :  当前app的bus name
 * p_object             :当前信号在app里面属于哪个obj
 * p_interface          ：当前信号在app里面属于哪个interface
 * p_signal_name        ：发送信号的名字
 * p_signal_value       :信号的具体内容
 */

int dbus_hal_send_signal(DBusConnection * p_connection ,char* p_object,char* p_interface, char* p_signal_name,char * p_signal_value)
{
    DBusMessage * msg;
    DBusMessageIter arg;
    dbus_uint32_t  serial =0;
    int ret;

    /*
     * 创建一个Message 发送一个信号
     * obj:         p_object
     * interface:   p_interface
     * signal name: p_signal_name
     */
    if((msg =dbus_message_new_signal(p_object,p_interface,p_signal_name))== NULL){
        fprintf(stderr,"MessageNULL\n");
        return -1;
    }
    /*
     * 给这个信号（messge）填上具体的内容p_signal_value
     */
    dbus_message_iter_init_append(msg,&arg);
    if(!dbus_message_iter_append_basic(&arg,DBUS_TYPE_STRING,&p_signal_value)){
        fprintf(stderr,"Out OfMemory!\n");
        return -1;
    }

    /*
     * 将信号从连接中发送
     */
    if( !dbus_connection_send(p_connection,msg,&serial)){
        fprintf(stderr,"Out of Memory!\n");
        return -1;
    }
    dbus_connection_flush(p_connection);
    printf("Signal Send Success:\r\n    object:%s interface:%s signal_name:%s signal_value:%s \r\n",p_object,p_interface,p_signal_name,p_signal_value);

   // 释放相关的分配的内存。
    dbus_message_unref(msg );
    return 0;

}

/*
 * 功能：得到 DBUS_BUS_SESSION 
 * p_bus_name         :  为当前app分配一个bus name
 */
DBusConnection* dbus_hal_get_dbus_connect(char* p_bus_name)
{
    DBusError err;
    DBusConnection * connection;
    int ret;

    /*
     * 步骤1:获取 session守护进程的总线
     */
    dbus_error_init(&err);

    connection =dbus_bus_get(DBUS_BUS_SESSION ,&err );
    if(dbus_error_is_set(&err)){
        fprintf(stderr,"ConnectionErr : %s\n",err.message);
        dbus_error_free(&err);
    }
    if(connection == NULL)
        return NULL;
    /*
     * 步骤2:给连接名分配 Bus name:  p_bus_name
     * 这个步骤不是必须的，但推荐这样处理
     */
#if 1
    ret =dbus_bus_request_name(connection,p_bus_name,DBUS_NAME_FLAG_REPLACE_EXISTING,&err);
    if(dbus_error_is_set(&err)){
        fprintf(stderr,"Name Err :%s\n",err.message);
        dbus_error_free(&err);
    }
    if(ret !=DBUS_REQUEST_NAME_REPLY_PRIMARY_OWNER)
        return NULL;
#endif
    printf("get connection success name is %s\r\n",p_bus_name);
    return connection;
}


/*
 * 功能：创建信号的匹配规则，并开启一个任务
 * p_connection         :  bus name
 * p_listen_interface   ： 需要监听的interface
 * p_listen_signal_name ： 需要监听的信号名字
 * signal_handle_therad ： 信号收到后的处理函数
 * user_data            ： 用户数据
 */
void dbus_hal_rev_signal(DBusConnection *p_connection,
                         char *p_listen_interface,
                         char *p_listen_signal_name)
{

    DBusMessage *msg;
    DBusMessageIter arg;
    DBusError err;
    int ret;
    char *sigvalue;
    char rule_buf[256];
    memset(rule_buf, 0, 256);

    dbus_error_init(&err);
    /*
     * 通知D-Bus daemon，希望监听来行接口 p_listen_interface 的信号
     */
    sprintf(rule_buf, "type='signal',interface='%s'", p_listen_interface);
    printf("rule:%s\r\n", rule_buf);

    dbus_bus_add_match(p_connection, rule_buf, &err);

    // 实际需要发送东西给daemon来通知希望监听的内容，所以需要flush
    dbus_connection_flush(p_connection);
    if (dbus_error_is_set(&err))
    {
        fprintf(stderr, "Match Error%s\n", err.message);
        dbus_error_free(&err);
    }
}
