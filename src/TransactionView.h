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

class TransactionView : public Component
					    ,public ButtonListener
{
	private:
	// Locally owned objects
	TextButton* backButton;
	DateComp*   dateComp;
	Label*		labelTransactionId;
	int 		transactionId;

	// ==============================================================
	// ButtonListener
    void buttonClicked (Button* buttonThatWasClicked);


public:
	TransactionView(int transId);
	virtual ~TransactionView();
};

#endif /* TRANSACTIONVIEW_H_ */
