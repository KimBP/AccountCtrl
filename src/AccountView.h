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
	// ===================================================
	// Helper class storing the unchecked posts in account
	class PostView
	{
		public:
			double balance;
			Post* post;

			PostView(Post* post, double prevBalance = 0)
			: post(post), balance(prevBalance+post->getValue())
			{
			}
			double balanceSet(double prevBalance) {
				return balance = prevBalance + post->getValue();
			}
	};
	// ===================================================

private:
	Account *account;
	TableListBox *table;

	OwnedArray<PostView> postViewArr;
	double startVal;

	enum {
		COL_DATE = 1,
		COL_USER,
		COL_DESC,
		COL_VAL,
		COL_BAL
	};

public:
	AccountView(Account *account);
	virtual ~AccountView();

	// Overloads
	int getNumRows();
	void paintRowBackground (Graphics& g, int rowNumber, int width, int height, bool rowIsSelected);
	void paintCell (Graphics &g, int rowNumber, int columnId, int width, int height, bool rowIsSelected);

	void paint(Graphics &g);
	void resized();


};

#endif /* ACCOUNTVIEW_H_ */
