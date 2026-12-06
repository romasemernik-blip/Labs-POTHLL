#pragma once
#include <memory>
#include "Template/Collection.h"

class Ticket_system;
class Session;

void menu_eighth_lab(Ticket_system& system, const Collection<std::shared_ptr<Session>>& sessions);