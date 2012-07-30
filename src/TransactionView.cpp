/*
 * transactionView.cpp
 *
 *  Created on: Jul 17, 2012
 *      Author: kbp
 */

#include "TransactionView.h"

TransactionView::TransactionView(int transId)
: transactionId_(transId)
, labelTransactionId_(0)
{
	addAndMakeVisible(labelTransactionId_ = new Label("Transaction ID: " + String (transId)));

}

TransactionView::~TransactionView() {
	// TODO Auto-generated destructor stub
}

void TransactionView::buttonClicked (Button* buttonThatWasClicked)
{
#if 0

	if (addButton == buttonThatWasClicked)
	{
		if (realPost->getVal() != virtPost->getVal())
		{


		}
		dateObj& date = dateComp->getDate();
		unsigned int transId = db->nextTransactionId();
		realPost->doPost(date, transId);
		virtPost->doPost(date, transId);
		firstTimeRealValChanged = true;
	}
#endif
}
