#include "frienditem.h"
#include "ui_frienditem.h"
#include"./net/def.h"
#include<QBitmap>
friendItem::friendItem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::friendItem)
{
    ui->setupUi(this);
}

friendItem::~friendItem()
{
    delete ui;
}
//保存到成员变量中并设置好友信息
void friendItem::setFriendInfo(int friendId, QString name, QString feeling, int iconId, int status)
{
    //1.保存到成员变量中
    m_friendId=friendId;
    m_name=name;
    m_iconId=iconId;
    m_status=status;
    m_feeling=feeling;
    //2.设置昵称和签名
    ui->lb_name->setText(m_name);
    ui->lb_feeling->setText(m_feeling);
    //3.设置头像
    //拼接头像图片文件的路径
    QString path=QString(":/tx/%1.png").arg(iconId);
    //判断是否在线
    if(_def_status_online==m_status)
    {
        //在线，亮显头像
        ui->pb_icon->setIcon(QIcon(path));
    }
    else
    {
        //不在线，暗显头像
        QBitmap bp;
        bp.load(path);
        ui->pb_icon->setIcon(bp);
    }
}

 //设置好友为下线状态
void friendItem::setFriendOffline()
{

    //设置状态为下线
    m_status=_def_status_offline;

    //头像暗显
    QString path=QString(":/tx/%1.png").arg(m_iconId);
    QBitmap bp;
    bp.load(path);
    ui->pb_icon->setIcon(bp);

    //重绘
    repaint();

}

void friendItem::on_pb_icon_clicked()
{
    //通知kernel，显示和当前好友的聊天窗口
    Q_EMIT sig_showChatDialog(m_friendId);
}

const QString &friendItem::name() const
{
    return m_name;
}

