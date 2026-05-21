#ifndef CKERNEL_H
#define CKERNEL_H

#include <QObject>
#include<QTextCodec>
#include "logindialog.h"
#include "./mediator/INetMediator.h"
#include"./net/def.h"
#include"frienditem.h"
#include"friendlist.h"
#include<QMap>
#include<QInputDialog>
#include"chatdialog.h"
class CKernel;
typedef void (CKernel::*PFUN)(char* data, int len, unsigned long from);
class CKernel : public QObject
{
    Q_OBJECT
public:
    explicit CKernel(QObject *parent = nullptr);
    ~CKernel();
    //给明函数指针数组初始化并存数据
    void setProtocol();

    //gb2312转成utf8
    QString gb2312ToUtf8(char* src);

    //utf8转成gb2312
    void utf8ToGb2312(QString src,char* dst,int len);


    //处理注册回复
    void dealRegisterRs(char* data,int len,unsigned long from);

    //处理登录回复
    void dealLoginRs(char* data,int len,unsigned long from);

    //处理好友信息
    void dealFriendInfo(char* data,int len,unsigned long from);

    //处理聊天请求
    void dealChatRq(char* data,int len,unsigned long from);

     //处理聊天回复
    void dealChatRs(char* data,int len,unsigned long from);

    //处理下线请求
    void dealOfflineRq(char* data,int len,unsigned long from);

    //处理添加好友请求
    void dealAddFriendRq(char* data,int len,unsigned long from);

    //处理添加好友回复
    void dealAddFriendRs(char* data,int len,unsigned long from);
signals:


private slots:
    //处理所有接收到的数据
    void slot_dealData(char* data, int len, unsigned long from);
    //处理注册数据，发给服务端
    void slots_registerData(QString name,QString tel,QString pass);
    //处理登录数据，发给服务端
    void slots_loginData(QString tel,QString pass);

    //处理显示和当前好友的聊天窗口的信号
    void slot_showChatDialog(int friendId);

    //处理聊天内容，发给服务端
    void slot_chatMessage(int friendId,QString content);

    //处理关闭程序的信号
    void slot_closeProcess();

    //处理下线信号
    void slot_offline();

    //处理添加好友的信号
    void slot_addFriend();



private:
    int m_id;
    QString m_name;
    LoginDialog* m_pLoginDlg;
    INetMediator* m_pMediator;
    FriendList* m_pFriendList;
    //声明函数指针数组
    PFUN m_protocol[_DEF_PROTOCOL_COUNT];

    //保存好友的对象friendItem
    QMap<int,friendItem*> m_mapIdToFriendItem;

    //保存跟好友的聊天窗口的对象
    QMap<int,ChatDialog*> m_mapIdToChatdlg;
};

#endif // CKERNEL_H
