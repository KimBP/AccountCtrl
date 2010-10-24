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

	Component* owner;
	int xMin;	// Upper left corner
	int yMin;	// Upper left corner
	int xBorder;	// Distance to stay from right edge
	int yBorder;	// Distance to stay from lower edge

public:
	AccountView(Component *owner, Account *account, int xMin,int yMin, int xBorder, int yBorder);
	virtual ~AccountView();

	// OVerloades
	int getNumRows();
	void paintRowBackground (Graphics& g, int rowNumber, int width, int height, bool rowIsSelected);
	void paintCell (Graphics &g, int rowNumber, int columnId, int width, int height, bool rowIsSelected);

	void paint(Graphics &g);
	void resized();


};

#endif /* ACCOUNTVIEW_H_ */
