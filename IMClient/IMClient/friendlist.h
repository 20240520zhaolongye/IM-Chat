#ifndef FRIENDLIST_H
#define FRIENDLIST_H

#include <QDialog>
#include<QVBoxLayout>
#include"frienditem.h"
#include<QCloseEvent>
#include<QMenu>
namespace Ui {
class FriendList;
}

class FriendList : public QDialog
{
    Q_OBJECT

signals:
    //通知kernel，下线
    void sig_offline();

    //通知kernel，添加好友
    void sig_addFriend();

public:
    explicit FriendList(QWidget *parent = nullptr);
    ~FriendList();
    //设置自己的信息
    void setUserInfo(QString name,QString feeling,int iconId);

    //添加好友到列表上
    void addFriend(friendItem *item);

    //重写父类关闭事件
private slots:
    void on_pb_menu_clicked();

    //点击菜单栏的槽函数
    void slot_menuTriggered(QAction* action);


    void closeEvent(QCloseEvent* event);
private:
    Ui::FriendList *ui;

    //定义一个垂直分布层
    QVBoxLayout *m_playout;

    //定义一个菜单
    QMenu * m_pMenu;

};

#endif // FRIENDLIST_H
