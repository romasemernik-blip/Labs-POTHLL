#pragma once
#include <memory>
#include <vector>
#include <list>
#include <unordered_map>
#include <iostream>
#include <string>
#include "Template/Collection.h"
#include "Class/Header/Ticket.h"

class Session;

class Ticket_system {
private:
    Collection<std::shared_ptr<Ticket>> reservation;
    Collection<std::unique_ptr<Ticket>> particle;
    std::list<std::string> action_history;
    std::unordered_map<std::string, std::shared_ptr<Ticket>> ticket_index;

public:
    Ticket_system() = default;

    bool in_shared_ticket(const std::shared_ptr<Ticket>& t);
    bool in_unique_ticket(std::unique_ptr<Ticket> t);
    Ticket_system& operator-=(const Ticket& t);
    Ticket_system& operator-=(const std::shared_ptr<Ticket>& t);

    void add_to_history(const std::string& action);
    void print_history() const;
    std::shared_ptr<Ticket> find_ticket(const std::string& film, int row, int place) const;

    const Collection<std::shared_ptr<Ticket>>& get_reservation() const { return reservation; }
    const Collection<std::unique_ptr<Ticket>>& get_particle() const { return particle; }
    
    void clear_all();
    void out_t_s() const;
    size_t shared_count() const;
    size_t unique_count() const;

    Ticket_system& operator+=(const std::shared_ptr<Ticket>& ticket_sh);
    Ticket_system& operator+=(std::unique_ptr<Ticket> ticket_un);

    friend std::ostream& operator<<(std::ostream& os, const Ticket_system& ts);
};