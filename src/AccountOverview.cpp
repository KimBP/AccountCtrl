/*
 * AccountOverview.cpp
 *
 *  Created on: 24/10/2010
 *      Author: kbp
 */

#include "AccountOverview.h"

AccountOverview::AccountOverview(Component *owner, DataBase* db, DataBase::AccountType accType, int xMin, int yMin, int xLen, int yLen )
: ListBox(T("AccountOverView")+String(accType),0)
  ,owner(owner)
  ,db(db)
  ,accType(accType)
  ,xMin(xMin)
  ,yMin(yMin)
  ,xLen(xLen)
  ,yLen(yLen)
{
	setModel(this);
}

AccountOverview::~AccountOverview() {
}

int AccountOverview::getNumRows()
{
	return db->size(accType);
}

void AccountOverview::paintListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected)
{
//	if (rowIsSelected)
//	{
//		g.fillAll (Colours::lightblue);
//	}

	g.setColour(Colours::black);
	g.setFont (height * 0.7f);


	String text=db->accountGet(accType,rowNumber)->nameGet()
			+ " : "
			+ String(db->accountGet(accType,rowNumber)->endValGet(),2);
	g.drawText (text, 5,0,width,height, Justification::centredLeft,true);
}


void AccountOverview::paint ( Graphics& g)
{
	g.fillAll (Colour (0xffc1d0ff));
	//g.fillAll (Colours::white.withAlpha (0.7f));
}
