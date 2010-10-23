/*
 * AccountView.h
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#ifndef ACCOUNTVIEW_H_
#define ACCOUNTVIEW_H_

#include "includes.h"
#include "Account.h"

class AccountView : public Component,
					public TableListBoxModel
{
private:
	Account *account;
	TableListBox *table;

public:
	AccountView(Component *owner, Account *account);
	virtual ~AccountView();

	// OVerloades
	int getNumRows();
	void paintRowBackground (Graphics& g, int rowNumber, int width, int height, bool rowIsSelected);
	void paintCell (Graphics &g, int rowNumber, int columnId, int width, int height, bool rowIsSelected);

	void paint(Graphics &g);
	void resized();


};

#endif /* ACCOUNTVIEW_H_ */
