/*
 * NewPostDialog.cpp
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#include "NewPostDialog.h"
#include "DataBase.h"
#include "Valeur.h"



NewPostDialog::NewPostDialog()
  : addButton(0)
  , endButton(0)
  , realSection(0)
  , virtSection(0)
  , balanceLabel(0)
  , dateComp(0)
  , mirroredRealTotal(0)
  , focusGiven(false)
{
	addAndMakeVisible(addButton = new TextButton(TRANS("Add"),"addButton"));
	addButton->addListener(this);

	addAndMakeVisible(endButton = new TextButton(TRANS("End"),"endButton"));
	endButton->addListener(this);

	addAndMakeVisible(realSection = new PostSection(DataBase::RealAccount, TRANS("Real accounts"), 1));
	realSection->setListener(this);

	addAndMakeVisible(virtSection = new PostSection(DataBase::VirtualAccount, TRANS("Virtual accounts"), 1));
	virtSection->setListener(this);

	addAndMakeVisible(balanceLabel = new Label("balance", String::empty));

	addAndMakeVisible(dateComp = new DateComp());

	updateBalance();
	centreWithSize(dialogWidth, getIdealHeight());
	setVisible(true);
	setAlwaysOnTop(true);
}

NewPostDialog::~NewPostDialog() {
	  deleteAndZero(addButton);
	  deleteAndZero(endButton);
	  deleteAndZero(realSection);
	  deleteAndZero(virtSection);
	  deleteAndZero(balanceLabel);
	  deleteAndZero(dateComp);
}

// ==============================================================
// Component
void NewPostDialog::paint (Graphics& g)
{
	if (!focusGiven)
	{
		// Start at the first real account
		realSection->getRow(0)->focusAccount();
		focusGiven = true;
	}
}

int NewPostDialog::getIdealHeight() const
{
	return realSection->getIdealHeight() + boundary
	     + virtSection->getIdealHeight() + boundary
	     + buttonHeight + boundary   // balance line
	     + buttonHeight + boundary;  // date and buttons
}

void NewPostDialog::resized()
{
	int y = 0;
	realSection->setBounds(0, y, getWidth(), realSection->getIdealHeight());
	y += realSection->getHeight() + boundary;
	virtSection->setBounds(0, y, getWidth(), virtSection->getIdealHeight());
	y += virtSection->getHeight() + boundary;
	balanceLabel->setBounds(boundary, y, getWidth() - 2*boundary, buttonHeight);

	addButton->setBounds(getWidth()-2*buttonWidth-2*boundary ,getHeight()-boundary-buttonHeight, buttonWidth,buttonHeight);
	endButton->setBounds(getWidth()-1*buttonWidth-1*boundary ,getHeight()-boundary-buttonHeight, buttonWidth,buttonHeight);
	dateComp->setBounds (0,getHeight()-boundary-buttonHeight, getWidth()-3*boundary-2*buttonWidth, buttonHeight);
}

void NewPostDialog::updateBalance()
{
	const int real = realSection->getTotal();
	const int virt = virtSection->getTotal();
	const int diff = real - virt;
	balanceLabel->setText(TRANS("Real") + " " + Valeur(real).asString()
	                      + "     " + TRANS("Virtual") + " " + Valeur(virt).asString()
	                      + "     " + TRANS("Difference") + " " + Valeur(diff).asString(),
	                      dontSendNotification);
	balanceLabel->setColour(Label::textColourId, diff == 0 ? Colours::black : Colours::red);
}

// ==============================================================
// ButtonListener
void NewPostDialog::buttonClicked (Button* buttonThatWasClicked)
{
	if (addButton == buttonThatWasClicked)
	{
		const int diff = realSection->getTotal() - virtSection->getTotal();
		if (diff != 0)
		{
			const bool postAnyway = AlertWindow::showOkCancelBox(AlertWindow::WarningIcon,
					TRANS("Real and virtual don't balance"),
					TRANS("The difference is") + " " + Valeur(diff).asString() + ".\n"
					+ TRANS("Post anyway?"),
					TRANS("Post"), TRANS("Cancel"), this);
			if (!postAnyway)
			{
				return;
			}
		}
		dateObj& date = dateComp->getDate();
		unsigned int transId = SingletonDataBase::Instance().nextTransactionId();
		realSection->doPost(date, transId);
		virtSection->doPost(date, transId);

		// Ready for the next transaction
		realSection->reset();
		virtSection->reset();
		mirroredRealTotal = 0;
		// Return/space ends the dialog; Tab wraps round to the first real
		// account for the next post
		endButton->grabKeyboardFocus();
	}
	else if (endButton == buttonThatWasClicked)
	{
    	DialogWindow* dw = findParentComponentOfClass<DialogWindow>();

        if (dw != 0)
        {
			dw->exitModalState (1234);
        }
	}
}

// ==============================================================
// PostSectionListener
void NewPostDialog::newRowDefaults(PostSection* section, int& val, String& user, String& desc)
{
	PostSection* other = (section == realSection) ? virtSection : realSection;

	// Text: from the row above, or else from the other section
	PostSection* source = section->getNumRows() > 0 ? section : other;
	if (source->getNumRows() > 0)
	{
		NewPostCom* row = source->getRow(source->getNumRows() - 1);
		user = row->getUser();
		desc = row->getDesc();
	}

	// Amount: whatever makes the two sides balance
	val = other->getTotal() - section->getTotal();
}

void NewPostDialog::sectionChanged(PostSection* section)
{
	// A single virtual row follows the real total until the user changes it
	if (section == realSection && virtSection->getNumRows() == 1)
	{
		NewPostCom* virtRow = virtSection->getRow(0);
		const int realTotal = realSection->getTotal();
		const int virtVal = virtRow->getVal();
		if ((virtVal == 0 || virtVal == mirroredRealTotal) && virtVal != realTotal)
		{
			virtRow->setVal(realTotal);
		}
		mirroredRealTotal = realTotal;
	}
	updateBalance();
}

void NewPostDialog::sectionResized(PostSection* /*section*/)
{
	setSize(getWidth(), getIdealHeight()); // The dialog window follows
	resized();
}
