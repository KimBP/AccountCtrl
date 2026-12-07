/*
 * PostSection.cpp
 */

#include "PostSection.h"
#include "Valeur.h"

PostSection::PostSection(DataBase::AccountType accType, const String& title, int minRows)
: accType(accType)
, minRows(minRows)
, listener(0)
, group(0)
, addButton(0)
, totalLabel(0)
{
	addAndMakeVisible(group = new GroupComponent("group", title));

	addAndMakeVisible(addButton = new TextButton("+", TRANS("Add a row (Ctrl++)")));
	addButton->addListener(this);
	addButton->setWantsKeyboardFocus(false);

	addAndMakeVisible(totalLabel = new Label("total", String::empty));
	totalLabel->setJustificationType(Justification::centredRight);

	for (int i = 0; i < minRows; i++)
	{
		appendRow(0, String::empty, String::empty);
	}
	updateRemoveButtons();
	updateTotal();
	setSize(600, getIdealHeight());
}

PostSection::~PostSection()
{
	cancelPendingUpdate();
	removeButtons.clear(true);
	rows.clear(true);
	deleteAndZero(totalLabel);
	deleteAndZero(addButton);
	deleteAndZero(group);
}

void PostSection::setListener(PostSectionListener* l)
{
	listener = l;
}

int PostSection::getNumRows() const
{
	return rows.size();
}

NewPostCom* PostSection::getRow(int index) const
{
	return rows[index];
}

int PostSection::getTotal() const
{
	int total = 0;
	for (int i = 0; i < rows.size(); i++)
	{
		total += rows[i]->getVal();
	}
	return total;
}

void PostSection::appendRow(int val, const String& user, const String& desc)
{
	NewPostCom* row = new NewPostCom(accType);
	rows.add(row);
	addAndMakeVisible(row);
	row->addListener(this);
	if (user.isNotEmpty()) row->setUser(user);
	if (desc.isNotEmpty()) row->setDesc(desc);
	if (val != 0)          row->setVal(val);

	TextButton* remove = new TextButton(CharPointer_UTF8("\xc3\x97"), TRANS("Remove this row (Ctrl+-)"));
	removeButtons.add(remove);
	addChildComponent(remove);
	remove->addListener(this);
	remove->setWantsKeyboardFocus(false);
}

void PostSection::addRow()
{
	int val = 0;
	String user, desc;
	if (listener != 0)
	{
		listener->newRowDefaults(this, val, user, desc);
	}
	appendRow(val, user, desc);
	layoutChanged();
	rows.getLast()->focusAccount();
}

void PostSection::reset()
{
	pendingRemoval.clear();
	removedPosts.clear();
	while (rows.size() > minRows)
	{
		removeButtons.removeLast(1, true);
		rows.removeLast(1, true);
	}
	for (int i = 0; i < rows.size(); i++)
	{
		rows[i]->setVal(0);
	}
	layoutChanged();
}

int PostSection::doPost(dateObj& date, unsigned int transId)
{
	int posted = 0;
	for (int i = 0; i < rows.size(); i++)
	{
		if (rows[i]->doPost(date, transId))
		{
			posted++;
		}
	}
	return posted;
}

void PostSection::loadPosts(const Array<Post*>& posts)
{
	for (int i = 0; i < posts.size(); i++)
	{
		if (i >= rows.size())
		{
			appendRow(0, String::empty, String::empty);
		}
		rows[i]->loadPost(posts[i]);
	}
	layoutChanged();
}

void PostSection::collectEdits(Array<DataBase::PostEdit>& edits) const
{
	for (int i = 0; i < removedPosts.size(); i++)
	{
		DataBase::PostEdit edit;
		edit.accType = accType;
		edit.post    = removedPosts[i];
		edit.account = 0;   // Deletes it
		edit.value   = 0;
		edits.add(edit);
	}
	for (int i = 0; i < rows.size(); i++)
	{
		edits.add(rows[i]->getEdit());
	}
}

int PostSection::getIdealHeight() const
{
	return headerHeight + rows.size() * (rowHeight + rowGap) + boundary;
}

void PostSection::updateRemoveButtons()
{
	// Rows can be removed as long as at least minRows stay
	const bool canRemove = rows.size() > minRows;
	for (int i = 0; i < removeButtons.size(); i++)
	{
		removeButtons[i]->setVisible(canRemove);
	}
}

void PostSection::updateTotal()
{
	totalLabel->setText(TRANS("Total") + ": " + Valeur(getTotal()).asString(), dontSendNotification);
}

void PostSection::layoutChanged()
{
	updateRemoveButtons();
	updateTotal();
	setSize(getWidth(), getIdealHeight()); // Calls resized() if the height changed
	resized();
	if (listener != 0)
	{
		listener->sectionResized(this);
		listener->sectionChanged(this);
	}
}

// ==============================================================
// Component
void PostSection::resized()
{
	const int width = getWidth();
	group->setBounds(0, 0, width, getHeight());

	const int buttonY = (headerHeight - 24) / 2;
	addButton->setBounds(width - boundary - smallButtonWidth, buttonY, smallButtonWidth, 24);
	totalLabel->setBounds(width - 2*boundary - smallButtonWidth - totalWidth, buttonY, totalWidth, 24);

	const int rowWidth = width - 2*boundary - smallButtonWidth;
	for (int i = 0; i < rows.size(); i++)
	{
		const int y = headerHeight + i * (rowHeight + rowGap);
		rows[i]->setBounds(0, y, rowWidth, rowHeight);
		removeButtons[i]->setBounds(rowWidth, y, smallButtonWidth, rowHeight);
	}
}

// ==============================================================
// ButtonListener
void PostSection::buttonClicked(Button* buttonThatWasClicked)
{
	if (buttonThatWasClicked == addButton)
	{
		addRow();
		return;
	}
	const int index = removeButtons.indexOf(static_cast<TextButton*>(buttonThatWasClicked));
	if (index >= 0)
	{
		removeRowRequested(rows[index]);
	}
}

// ==============================================================
// NewPostComListener
void PostSection::valChanged(NewPostCom* /*newPostCom*/, int /*val*/)
{
	updateTotal();
	if (listener != 0)
	{
		listener->sectionChanged(this);
	}
}

void PostSection::valEdited(NewPostCom* newPostCom)
{
	valChanged(newPostCom, newPostCom->getVal());
}

void PostSection::addRowRequested(NewPostCom* /*newPostCom*/)
{
	addRow();
}

void PostSection::removeRowRequested(NewPostCom* newPostCom)
{
	if (rows.size() - pendingRemoval.size() <= minRows)
	{
		return;
	}
	pendingRemoval.addIfNotAlreadyThere(newPostCom);
	triggerAsyncUpdate();
}

void PostSection::handleAsyncUpdate()
{
	int focusIndex = -1;
	for (int i = 0; i < pendingRemoval.size(); i++)
	{
		const int index = rows.indexOf(pendingRemoval[i]);
		if (index >= 0)
		{
			if (rows[index]->getOrigPost() != 0)
			{
				removedPosts.add(rows[index]->getOrigPost());
			}
			removeButtons.remove(index, true);
			rows.remove(index, true);
			focusIndex = index - 1;
		}
	}
	pendingRemoval.clear();
	layoutChanged();

	// Continue in the row above the removed one
	if (rows.size() > 0)
	{
		rows[jlimit(0, rows.size() - 1, focusIndex)]->focusAccount();
	}
}
