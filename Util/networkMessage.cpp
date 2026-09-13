#include "networkMessage.h"

networkMessage::networkMessage()
{      
	mMessageType = 0;
	mPlayerNetworkId = "null";
}

int networkMessage::getMessageHeader(unsigned char* data)
{
	int z = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
	return z;
}

int networkMessage::getMessageSize(unsigned char* data)
{
	int z = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
	return z;
}

int networkMessage::getSerializedSize()
{
	return mSize;
}