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

class AccountOverview :  public Component, public TableListBoxModel
{
private:
	DataBase *db;
	DataBase::AccountType accType;
	TableListBox *table;
	GroupComponent *groupComponent;
	double balance;
	Label *balanceLabel;

public:
	AccountOverview(DataBase* db, DataBase::AccountType accType);

	virtual ~AccountOverview();

	int getNumRows();
	void resized();

	void paintRowBackground (	Graphics& g,
								int rowNumber,
								int width,
								int height,
								bool rowIsSelected)
	{/* empty */};

	void paintCell(Graphics& g, int rowNumber, int columnId,
			int width,	int height,	bool isRowSelected);

	void paint ( Graphics& g);

private:
	double calcBalance();
};

#endif /* ACCOUNTOVERVIEW_H_ */
