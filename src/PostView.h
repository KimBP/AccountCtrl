/*
 * PostView.h
 *
 *  Created on: Jul 23, 2012
 *      Author: kbp
 *
 *      Purpose is to show data from one single post in one line ala
 *
 *      Account    User   Text       Value
 *
 */

#ifndef POSTVIEW_H_
#define POSTVIEW_H_

#include "includes.h"
#include "DataBase.h"

class PostView : public Component
{
public:
	PostView(Post const * post);
	virtual ~PostView();

	// ==============================================================
	// Component
    void paint (Graphics& g);
    void resized();
    void visibilityChanged();

private:
	Post const* post_;
	Label* 		labelAccount_;
	Label*		labelUser_;
	Label*		labelDesc_;
	Label*		labelValue_;
};

#endif /* POSTVIEW_H_ */
