#include "Class/Header/Ticket_system.h"
#include "Class/Header/Session.h"
#include "Exception/Header/All_exceptions.h"
#include <iostream>
#include <algorithm>

using namespace std;

static string make_key(const string& film, int row, int place) {
    return film + "_" + to_string(row) + "_" + to_string(place);
}

bool Ticket_system::in_shared_ticket(const shared_ptr<Ticket>& t) {
    if (!t) throw Invalid_Data_Exception("Ticket is null");
    auto s = t->get_session();
    if (!s) throw Relation_Exception("Ticket has no session");
    
    string key = make_key(s->get_film(), t->get_row(), t->get_place());
    if (ticket_index.find(key) != ticket_index.end()) {
        throw Duplicate_Id_Exception("Seat is already sold");
    }

    s->sell_seat();
    try {
        reservation.add(t);
        ticket_index.try_emplace(key, t); 
        add_to_history("Sold ticket for " + s->get_film());
    } catch (...) {
        s->return_seat();
        throw;
    }
    return true;
}

bool Ticket_system::in_unique_ticket(unique_ptr<Ticket> t) {
    if (!t) throw Invalid_Data_Exception("Ticket is null");
    auto s = t->get_session();
    if (!s) throw Relation_Exception("Ticket has no session");

       if (string key = make_key(s->get_film(), t->get_row(), t->get_place()); 
        ticket_index.find(key) != ticket_index.end()) {
        throw Duplicate_Id_Exception("Seat is already sold");
    }

    s->sell_seat();
    try {
        particle.add(move(t));
        add_to_history("Sold unique ticket for " + s->get_film());
    } catch (...) {
        s->return_seat();
        throw;
    }
    return true;
}

Ticket_system& Ticket_system::operator-=(const Ticket& t) {
    if (int i = reservation.find_if([&t](const auto& p){ return *p == t; }); i != -1) {
        auto ticket = reservation.get(i);
        string key = make_key(ticket->get_session()->get_film(), ticket->get_row(), ticket->get_place());
        
        if (ticket->get_session()) ticket->get_session()->return_seat();
        ticket_index.erase(key); 
        reservation.remove_at(i);
        add_to_history("Removed ticket");
        return *this;
    }
    throw Object_Not_Found_Exception("Ticket not found");
}

Ticket_system& Ticket_system::operator-=(const shared_ptr<Ticket>& t) {
    if (!t) throw Invalid_Data_Exception("Ticket is null");
    *this -= *t;
    return *this;
}

void Ticket_system::add_to_history(const string& action) {
    action_history.push_back(action);
    if (action_history.size() > 20) action_history.pop_front();
}

void Ticket_system::print_history() const {
    cout << "\n--- Action History ---\n";
    for (const auto& act : action_history) cout << "- " << act << "\n";
}

shared_ptr<Ticket> Ticket_system::find_ticket(const string& film, int row, int place) const {
    string key = make_key(film, row, place);
    if (auto it = ticket_index.find(key); it != ticket_index.end()) {
        return it->second;
    }
    return nullptr;
}

void Ticket_system::clear_all() {
    reservation.clear();
    particle.clear();
    ticket_index.clear();
    action_history.clear();
}

void Ticket_system::out_t_s() const {
    cout << "Ticket System Database\n";
    for (const auto& t : reservation) t->out_t();
    for (const auto& t : particle) t->out_t();
}

size_t Ticket_system::shared_count() const { return reservation.size(); }
size_t Ticket_system::unique_count() const { return particle.size(); }

Ticket_system& Ticket_system::operator+=(const shared_ptr<Ticket>& ticket_sh) {
    in_shared_ticket(ticket_sh);
    return *this;
}

Ticket_system& Ticket_system::operator+=(unique_ptr<Ticket> ticket_un) {
    in_unique_ticket(std::move(ticket_un));
    return *this;
}

ostream& operator<<(ostream& os, const Ticket_system& ts) {
    os << "Ticket System Database\n";
    for (const auto& t : ts.reservation) os << *t;
    for (const auto& t : ts.particle)    os << *t;
    return os;
}