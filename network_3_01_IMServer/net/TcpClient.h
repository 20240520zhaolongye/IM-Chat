#pragma once
#include"INet.h"
class TcpClient :public INet
{
public:
	TcpClient(INetMediator* p);
	~TcpClient();
	//初始化网络
	bool initNet();

	//发送数据（udp:ip ulong类型，决定发给谁：tcp：socket uint,决定了发给谁）
	bool sendData(char* data, int len, unsigned long to);

	//接收数据（放在线程里）
	void recvData();

	//关闭网络（回收线程资源，关闭套接字，卸载库）
	void unInitNet();

	static unsigned __stdcall recvThread(void* lpVoid);
protected:
	HANDLE m_handle;
};