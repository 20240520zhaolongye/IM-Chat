#include "friendlist.h"
#include "ui_friendlist.h"
#include<QMessageBox>
#include<QDebug>
FriendList::FriendList(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::FriendList)
{
    ui->setupUi(this);

    //new 一个垂直分布层的对象
    m_playout=new QVBoxLayout;
    //设置小控件之间的间距
    m_playout->setSpacing(3);

    //设置小控件和大控件之间的间距
    m_playout->setContentsMargins(0,0,0,0);

    //把层设置到大控件上
    ui->wdg_list->setLayout(m_playout);

    //new一个菜单的对象
    m_pMenu=new QMenu(this);

    //添加菜单项
    m_pMenu->addAction("添加好友");
    m_pMenu->addAction("系统设置");

    //绑定点击菜单栏的信号和槽函数
    connect(m_pMenu,&QMenu::triggered,
            this,&FriendList::slot_menuTriggered);
}

FriendList::~FriendList()
{
    if(m_playout)
    {
        delete m_playout;
        m_playout=nullptr;
    }
    delete ui;
}

void FriendList::setUserInfo(QString name, QString feeling, int iconId)
{
    ui->lb_name->setText(name);
    ui->le_feeling->setText(feeling);
    //拼接头像图片文件的路径
    QString path=QString(":/tx/%1.png").arg(iconId);
    ui->pb_icon->setIcon(QIcon(path));
}

//添加好友到列表上
void FriendList::addFriend(friendItem *item)
{
    m_playout->addWidget(item);
}
//重写父类关闭事件
void FriendList::closeEvent(QCloseEvent *event)
{

    //忽略关闭事件（如果不忽略，不管子类是否处理关闭事件，父类都会处理）
    event->ignore();

    //弹出询问窗口，询问用户是否确认关闭
    if(QMessageBox::Yes==QMessageBox::question(this,"询问","是否确认关闭？"))
    {
        //通知kernel，下线
        Q_EMIT sig_offline();
    }


}

//在鼠标点击的位置向上弹出一个菜单栏

void FriendList::on_pb_menu_clicked()
{
    //1.获取鼠标点击的位置
    QPoint p=QCursor::pos();
    //获取菜单栏的绝对大小
    QSize size=m_pMenu->sizeHint();

    //2.显示菜单
    QPoint pa=QPoint(p.x(),p.y()-size.height());
    m_pMenu->exec(pa);




}
//点击菜单栏的槽函数
void FriendList::slot_menuTriggered(QAction *action)
{
    qDebug()<<__func__;
    //判断用户点击的是哪个菜单项
    if(action->text()=="添加好友")
    {
        //通知kernel，添加好友
        Q_EMIT sig_addFriend();
    }
    else if(action->text()=="系统设置")
    {
        qDebug()<<"系统设置";
    }
}

