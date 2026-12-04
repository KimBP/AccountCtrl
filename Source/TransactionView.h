/*
 * transactionView.h
 *
 *  Created on: Jul 17, 2012
 *      Author: kbp
 */

#ifndef TRANSACTIONVIEW_H_
#define TRANSACTIONVIEW_H_

#include "includes.h"
#include "DataBase.h"
#include "DateComp.h"
#include "PostView.h"

class TransactionView : public Component
					    //,public ButtonListener
{
	private:
	int 		transactionId_;
	OwnedArray<PostView>   realPost_;
	OwnedArray<PostView>   virtPost_;
	GroupComponent *groupTransaction_;
	GroupComponent *groupReal_;
	GroupComponent *groupVirt_;
	Label* labelDiscrepancy_;
	Label* labelTransactionDate_;

	static const int buttonHeight = 30;
	static const int boundary = 10;

	// Places all child components (when apply is true) and returns the
	// height the layout needs. One function, so size and layout always agree.
	int layout(bool apply);

	// ==============================================================
	// Component
	void resized();

	// ==============================================================
	// ButtonListener
    //void buttonClicked (Button* buttonThatWasClicked);


public:
	TransactionView(int transId);
	virtual ~TransactionView();
};

#endif /* TRANSACTIONVIEW_H_ */
