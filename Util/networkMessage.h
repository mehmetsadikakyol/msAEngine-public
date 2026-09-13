#pragma once

#include <string>

class networkMessage
{
public:
	networkMessage();

	int getMessageHeader(unsigned char* data);

	int getMessageSize(unsigned char* data);

	virtual int getSerializedSize();

	virtual void deserialize(unsigned char* data) = 0;

	virtual unsigned char* serialize() = 0;

	int mMessageType;

	int mSize;

	std::string mPlayerNetworkId;	
};

