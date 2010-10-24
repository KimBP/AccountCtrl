/*
 * AccountOverview.h
 *
 *  Created on: 24/10/2010
 *      Author: kbp
 */

#ifndef ACCOUNTOVERVIEW_H_
#define ACCOUNTOVERVIEW_H_

#include "includes.h"
#include "DataBase.h"

class AccountOverview :  public ListBox, public ListBoxModel
{
private:
	Component *owner;
	DataBase *db;
	DataBase::AccountType accType;
	int xMin;
	int yMin;
	int xLen;
	int yLen;

public:
	AccountOverview(Component *owner, DataBase* db, DataBase::AccountType accType, int xMin, int yMin, int xLen, int yLen );

	virtual ~AccountOverview();

	int getNumRows();

	void paintListBoxItem(int rowNumber, Graphics& g, int width, int height, bool rowIsSelected);

	void paint ( Graphics& g);
};

#endif /* ACCOUNTOVERVIEW_H_ */
