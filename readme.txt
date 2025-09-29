1.工具 dus_handle.c   发送进程 app1.c  读取进程 app2.c  
2.静态编译  app2   
gcc -o app2 app2.c dbus_handle.c -I . -I /usr/include/dbus-1.0 
-I /usr/lib/x86_64-linux-gnu/dbus-1.0/include 
-L /usr/lib/x86_64-linux-gnu/ -ldbus-1 -lpthread  
app1   
gcc -o app1 app1.c dbus_handle.c -I . -I /usr/include/dbus-1.0 
-I /usr/lib/x86_64-linux-gnu/dbus-1.0/include 
-L /usr/lib/x86_64-linux-gnu/ -ldbus-1
3.实现功能     
app1 -> dbus ->app2   signal发送

#define _APP2_ADDRESS_BUS_NAME ((char *)"com.app2")  定义的bus链接  
#define _APP2_OBJECT_1 ((char *)"/com/app2/object1")  对象
#define _APP2_OBJECT_1_INTERFACE_1 ((char *)"org.app2.object1.interface1") 接口
#define _APP2_OBJECT_1_INTERFACE_2 ((char *)"org.app2.object1.interface2")
#define _APP1_ADDRESS_BUS_NAME ((char *)"com.app1")
#define _APP1_OBJECT_1 ((char *)"/com/app1/object1")
#define _APP1_OBJECT_1_INTERFACE_1 ((char *)"org.app1.object1.interface1")
#define _APP1_OBJECT_1_INTERFACE_2 ((char *)"org.app1.object1.interface2")  

主要函数  
dbus_handle.h  
int dbus_hal_send_signal(DBusConnection *p_connection, char *p_object, char *p_interface, char *p_signal_name, char *p_signal_value);
DBusConnection *dbus_hal_get_dbus_connect(char *p_bus_name);
void dbus_hal_rev_signal(DBusConnection *p_connection,
                         char *p_listen_interface,
                         char *p_listen_signal_name);


基础参数
DBusConnection * p_connection ,  链接号
char* p_object,   对象
char* p_interface,   接口
 char* p_signal_name,  信号名
 char * p_signal_value  信号值

  DBusError err;链接错误消息体
    DBusConnection * connection; 链接句柄

  DBusMessage * msg; 信息句柄
    DBusMessageIter arg; 
    dbus_uint32_t  serial =0;

基础api  

注册链接
dbus_error_init(&err); 初始化错误
connection =dbus_bus_get(DBUS_BUS_SESSION ,&err ); 链接会话总线
ret =dbus_bus_request_name(connection,p_bus_name,
    DBUS_NAME_FLAG_REPLACE_EXISTING,&err) 链接起名字

发送
msg =dbus_message_new_signal(p_object,p_interface,p_signal_name) 创建新的消息对象
dbus_message_iter_init_append(msg,&arg); 填充初始化
dbus_message_iter_append_basic(&arg,DBUS_TYPE_STRING,&p_signal_value) 填充值
dbus_connection_send(p_connection,msg,&serial)  将构造好的消息放入 D-Bus 连接的内部发送缓存中，
等待被写入套接字，其中那个serial为传递信息的32位唯一序列号
dbus_connection_flush(p_connection); 将缓存立即写入bus,清除缓存
dbus_message_unref(msg );释放消息内存

接收信息
！如果想让持续接受信号，接收的主线程不可以提前退出
sprintf(rule_buf, "type='signal',interface='%s'", p_listen_interface);
dbus_bus_add_match(p_connection, rule_buf, &err); 注册规则，实现订阅机制

DBusConnection *p_connection = (DBusConnection *)user_data;还原连接指针
dbus_connection_read_write(p_connection, 0); 阻塞读取
msg = dbus_connection_pop_message(p_connection); 弹出信息
dbus_message_is_signal(msg, _APP1_OBJECT_1_INTERFACE_1, "signal_test_1_1")确认信号

 dbus_message_iter_get_basic(&arg, &sigvalue); 获取消息

 pthread_create(&id, NULL, app2_signal_handle, _p_dbus_connect) 多线程读取数据


4.一些错误  
fatal error: 'dbus/dbus-arch-deps.h' file not found
libdbus 将这个头文件放在了别处，指定路径即可