/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Intern.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgermano <dgermano@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/15 12:11:21 by dgermano          #+#    #+#             */
/*   Updated: 2025/07/15 15:32:35 by dgermano         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Intern.hpp"

AForm* Intern::makeForm (std::string form, std::string target)
{
    AForm* rtn_form = NULL;
    std::map<std::string, AForm* > forms;
    forms["PresidentialPardonForm"] = new PresidentialPardonForm(target);
    forms["RobotomyRequestForm"] = new RobotomyRequestForm(target);
    forms["ShrubberyCreationForm"] = new ShrubberyCreationForm(target);
    
    for (std::map<std::string, AForm*>::iterator _form = forms.begin(); _form != forms.end(); ++_form)
    {
        if(_form->first == form)
            rtn_form = _form->second;
        else 
            delete _form->second;
    }
    (!rtn_form) ? throw InternException() : forms.clear();
    return (rtn_form);
};

const char * Intern::InternException::what() const throw(){ return ("The form was not recognized");};
Intern::Intern( void ){};
Intern::Intern( const Intern & copy ){ *this = copy; };
Intern & Intern::operator=(const Intern & obj){if (this == &obj) return (*this); return (*this);}
Intern::~Intern( void ){};

