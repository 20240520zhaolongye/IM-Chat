#include "logindialog.h"
#include "ui_logindialog.h"
#include<QDebug>
#include<QMessageBox>
LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{
    ui->setupUi(this);
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::closeEvent(QCloseEvent *event)
{
    //通知kernel，关闭程序
    Q_EMIT sig_closeProcess();
}


void LoginDialog::on_pb_clear_register_clicked()
{
    ui->le_name_register->setText("");
    ui->le_password_register->setText("");
    ui->le_tel_register->setText("");
}


void LoginDialog::on_pb_commit_register_clicked()
{
    //1.从控件上获取用户输入的数据、
    QString name=ui->le_name_register->text();
    QString tel=ui->le_tel_register->text();
    QString pass=ui->le_password_register->text();
    qDebug()<<"name:"<<name<<",tel:"<<tel<<",pass:"<<pass;
    QString nameTmp=name;
    QString telTmp=tel;
    QString passTmp=pass;

    //2.校验数据的合法性
    //2.1、校验是否为空或者全空格
    if(name.isEmpty()||tel.isEmpty()||pass.isEmpty()||
       nameTmp.remove(" ").isEmpty()||telTmp.remove(" ").isEmpty()||
       passTmp.remove(" ").isEmpty())
    {
        QMessageBox::about(this,"提示","输入不能为空或者全空格");
        return;
    }



    //2.1、检查长度是否合法
    if(name.length()>10||tel.length()!=11||pass.length()>15)
    {
        QMessageBox::about(this,"提示","昵称不超过10，电话号码必须11，密码不超过15");
        return;
    }


    ////2.3、内容是否合法（昵称和密码只能是字母、数字、下划线，电话号码必须是全数字）

    //正则表达式（四阶段学）

    //3.把数据发给kernel

    Q_EMIT sig_registerData(name,tel,pass);
}


void LoginDialog::on_pb_clear_clicked()
{
    ui->le_password->setText("");
    ui->le_tel->setText("");
}


void LoginDialog::on_pb_commit_clicked()
{
    //1.从控件上获取用户输入的数据、
    QString tel=ui->le_tel->text();
    QString pass=ui->le_password->text();
    qDebug()<<"tel:"<<tel<<",pass:"<<pass;
    QString telTmp=tel;
    QString passTmp=pass;

    //2.校验数据的合法性
    //2.1、校验是否为空或者全空格
    if(tel.isEmpty()||pass.isEmpty()||
       telTmp.remove(" ").isEmpty()||
       passTmp.remove(" ").isEmpty())
    {
        QMessageBox::about(this,"提示","输入不能为空或者全空格");
        return;
    }



    //2.1、检查长度是否合法
    if(tel.length()!=11||pass.length()>15)
    {
        QMessageBox::about(this,"提示","电话号码必须11，密码不超过15");
        return;
    }


    //2.3、内容是否合法（密码只能是字母、数字、下划线，电话号码必须是全数字）

    //正则表达式（四阶段学）

    //3.把数据发给kernel

    Q_EMIT sig_loginData(tel,pass);
}

