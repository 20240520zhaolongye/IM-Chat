#include"Udp.h"
#include"../mediator/UdpMediator.h"
Udp::Udp(INetMediator* p) :m_handle(nullptr)
{
	m_pMediator = p;
}
Udp::~Udp()
{

}
//接收数据的线程函数（调用接收数据的函数）
unsigned _stdcall  Udp::recvThread(void* lpVoid)
{
	Udp* pThis = (Udp*)lpVoid;
	pThis->recvData();
	return 1;
}
//初始化网络:加载库，创建套接字，绑定ip和端口，创建接收数据的线程
bool Udp::initNet()
{
	//1.加载库
	WORD version = MAKEWORD(_DEF_VERSION_HIGH, _DEF_VERSION_LOW);
	WSADATA data = {};
	int err = WSAStartup(version, &data);
	if (0 != err)
	{
		cout << "WSAStartup fail" << endl;
		return false;
	}
	//判断版本号是否正确
	if (_DEF_VERSION_HIGH == HIBYTE(data.wVersion) && _DEF_VERSION_LOW == LOBYTE(data.wVersion))
	{
		cout << "WSAStartup success" << endl;
	}
	else
	{
		cout << "WSAStartup version error" << endl;
		return false;
	}


	//2.创建套接字
	m_sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (INVALID_SOCKET == m_sock)
	{
		cout << "socket error:" << WSAGetLastError() << endl;
		return false;
	}
	else
	{
		cout << "socket success" << endl;
	}



	//3.绑定ip和端口
	sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(_DEF_UDP_PORT);
	addr.sin_addr.S_un.S_addr = INADDR_ANY;
	err = bind(m_sock, (sockaddr*)&addr, sizeof(addr));
	if (SOCKET_ERROR == err)
	{
		cout << "bind error:" << WSAGetLastError() << endl;
		return false;
	}
	else
	{
		cout << "bind success" << endl;
	}

	//4.创建接收数据的线程

	//CreateThread和ExitThread是一对，如果在线程中掉用C++运行时库（例如strcpy），这些函数回申请空间并且自己不释放
	//ExitThread在退出线程的时候不会回收申请的空间，就会造成内存泄露
	//_beginthreadex和_endthreadex是一对，_endthreadex在退出线程的时候先回收空间，再调用ExitThread
	m_handle = (HANDLE)_beginthreadex(
		0/* 线程安全级别，0是默认的安全级别 */,
		0/* 线程堆栈大小，0是使用默认对战大小1M*/,
		&recvThread/*线程要执行的函数的起始地址*/,
		this/* 线程要执行的函数参数 */,
		0/*线程创建的状态，0是创建以后立刻开始运行，CREATE_SUSPENDED是创建以后挂起 */,
		nullptr/*创建线程以后，操作系统给每个线程分配的线程id*/);



	return true;
}

// 发送数据(udp:ip ulong类型，决定发给谁;tcp:socket uint，决定了发给谁)
bool Udp::sendData(char* data, int len, unsigned long to) {
	sockaddr_in addr;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(_DEF_UDP_PORT);
	addr.sin_addr.S_un.S_addr = to;
	int nSendNum = sendto(m_sock, data, len, 0, (sockaddr*)&addr, sizeof(addr));
	if (SOCKET_ERROR == nSendNum) {
		cout << "sendto error:" << WSAGetLastError() << endl;
		return false;
	}
	return true;
}

// 接收数据(放在线程里)
void Udp::recvData() {
	//cout << __func__ << endl;
	int nRecvNum = 0;
	char recvBuf[4096] = "";
	sockaddr_in addrFrom = {};
	int size = sizeof(addrFrom);
	while (m_isRunning) {
		//cout << __func__ << endl;
		nRecvNum = recvfrom(m_sock, recvBuf, sizeof(recvBuf), 0, (sockaddr*)&addrFrom, &size);
		if (nRecvNum > 0) {
			//接收一个数据包成功
			//根据接收数据的大小申请一个新空间
			char* pPack = new char[nRecvNum];
			//把接收到的数据拷贝到新空间中
			memcpy(pPack, recvBuf, nRecvNum);
			//把接收到的数据传给中介者类
			m_pMediator->transmitData(pPack, nRecvNum, addrFrom.sin_addr.S_un.S_addr);
		}
		else {
			cout << "recvfrom error:" << WSAGetLastError() << endl;
			break;
		}

	}
}



//关闭网络(回收线程资源、关闭套接字、卸载库)
void Udp::unInitNet() {
	//1、回收线程资源
	//创建线程时，操作系统给每个线程分配3个资源:句柄、线程id、内核对象，引用计数器是2
	//想要回收线程资源，就需要让引用计数器变成0:结束线程工作;关闭句柄
	m_isRunning = false;
	if (m_handle) {
		// WaitForSingle0bject的返回值如果等于WAIT_TIMEOUT，就说明等待的线程在等待时间结束后，还在继续运行
		if (WAIT_TIMEOUT == WaitForSingleObject(m_handle/*等待哪个线程，就填哪个线程句柄*/, 1000/*等待的时间，单位是亳秒*/)) {
			//如果线程还继续运行，就强制杀死线程
			TerminateThread(m_handle, -1);
		}
		// 关闭句柄
		CloseHandle(m_handle);
		m_handle = nullptr;
	}

	// 2、关闭套接字
	if (!m_sock && INVALID_SOCKET != m_sock) {
		closesocket(m_sock);
	}

	//3、卸载库
	WSACleanup();
}