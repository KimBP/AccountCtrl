/*
 * Valeur.h
 *
 *  Created on: Jan 20, 2012
 *      Author: kbp
 */

#ifndef VALEUR_H_
#define VALEUR_H_

#include "includes.h"

class Valeur {
private:
	int val_;

public:
	Valeur(int val) : val_(val){};
	virtual ~Valeur() {};


	String asString() {
		double dispVal = val_;
		dispVal /= 100;
		return  String(dispVal,2)+T("  ");
	}
};

class ValeurEditor : public TextEditor
{
public:
	ValeurEditor(const String& componentName = String::empty,
			 juce_wchar passwordCharacter = 0)
			: TextEditor(componentName, passwordCharacter)
	{
		setMultiLine(false);
		setSelectAllWhenFocused(true);
		setInputRestrictions(0,String("0123456789.-,"));
	}

	void setVal(int val,const bool sendTextChangeMessage = true) {
		setText(Valeur(val).asString(), sendTextChangeMessage);
	}

	int getVal() {
		double asdouble = getText().replaceCharacter(juce_wchar(','),juce_wchar('.')).getDoubleValue()*100;
		return (asdouble > 0.0 ? asdouble + 0.5 : asdouble - 0.5);
	}
};

#endif /* VALEUR_H_ */
