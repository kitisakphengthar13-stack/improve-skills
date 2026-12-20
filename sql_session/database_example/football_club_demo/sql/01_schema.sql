-- PostgreSQL: run in a NEW database, e.g. football_demo.
-- No DROP/TRUNCATE statements. Run once in a new database.
BEGIN;
CREATE SCHEMA football;
SET LOCAL search_path TO football, public;

CREATE TABLE clubs (
    club_id text PRIMARY KEY,
    club_name text NOT NULL UNIQUE,
    country text NOT NULL
);
CREATE TABLE players (
    player_id text PRIMARY KEY,
    player_name text NOT NULL,
    birth_date date NOT NULL,
    preferred_position text NOT NULL CHECK (preferred_position IN ('GK','DF','MF','FW'))
);
CREATE TABLE seasons (
    season_id text PRIMARY KEY,
    start_date date NOT NULL,
    end_date date NOT NULL CHECK (end_date >= start_date)
);
CREATE TABLE competitions (
    competition_id text PRIMARY KEY,
    competition_name text NOT NULL UNIQUE,
    competition_type text NOT NULL CHECK (competition_type IN ('LEAGUE','CUP'))
);

-- Player membership and contract terms are season-specific; do not overwrite past seasons.
CREATE TABLE registrations (
    club_id text REFERENCES clubs ON UPDATE CASCADE ON DELETE RESTRICT,
    season_id text REFERENCES seasons ON UPDATE CASCADE ON DELETE RESTRICT,
    player_id text REFERENCES players ON UPDATE CASCADE ON DELETE RESTRICT,
    shirt_number integer NOT NULL CHECK (shirt_number BETWEEN 1 AND 99),
    annual_salary_gbp numeric(14,2) NOT NULL CHECK (annual_salary_gbp >= 0),
    PRIMARY KEY (club_id, season_id, player_id),
    UNIQUE (club_id, season_id, shirt_number)
);

-- A campaign is a club's participation in a competition for a season.
-- A trophy is derived from finish_status = CHAMPION, not stored twice.
CREATE TABLE campaigns (
    club_id text REFERENCES clubs ON UPDATE CASCADE ON DELETE RESTRICT,
    season_id text REFERENCES seasons ON UPDATE CASCADE ON DELETE RESTRICT,
    competition_id text REFERENCES competitions ON UPDATE CASCADE ON DELETE RESTRICT,
    finish_status text NOT NULL CHECK (finish_status IN ('IN_PROGRESS','CHAMPION','RUNNER_UP','ELIMINATED','COMPLETED')),
    PRIMARY KEY (club_id, season_id, competition_id)
);
-- One champion per competition per season (for this demo's competition rules).
CREATE UNIQUE INDEX one_champion_per_season ON campaigns (season_id, competition_id) WHERE finish_status = 'CHAMPION';

CREATE TABLE tactics (
    tactic_id text PRIMARY KEY,
    club_id text NOT NULL REFERENCES clubs ON UPDATE CASCADE ON DELETE RESTRICT,
    season_id text NOT NULL REFERENCES seasons ON UPDATE CASCADE ON DELETE RESTRICT,
    tactic_name text NOT NULL,
    formation text NOT NULL,
    pressing text NOT NULL CHECK (pressing IN ('LOW','MEDIUM','HIGH')),
    notes text NOT NULL,
    UNIQUE (tactic_id, club_id, season_id)
);
-- A slot represents a role, not a specific player. Coordinates are normalized 0..100.
CREATE TABLE tactic_slots (
    tactic_id text REFERENCES tactics ON UPDATE CASCADE ON DELETE CASCADE,
    slot_code text,
    role_name text NOT NULL,
    x_pct integer NOT NULL CHECK (x_pct BETWEEN 0 AND 100),
    y_pct integer NOT NULL CHECK (y_pct BETWEEN 0 AND 100),
    PRIMARY KEY (tactic_id, slot_code)
);

-- Each match is recorded from one managed club's perspective.
CREATE TABLE matches (
    match_id text PRIMARY KEY,
    club_id text NOT NULL,
    season_id text NOT NULL,
    competition_id text NOT NULL,
    opponent_id text NOT NULL REFERENCES clubs ON UPDATE CASCADE ON DELETE RESTRICT,
    tactic_id text NOT NULL,
    match_date date NOT NULL,
    venue text NOT NULL CHECK (venue IN ('HOME','AWAY','NEUTRAL')),
    goals_for integer NOT NULL CHECK (goals_for >= 0),
    goals_against integer NOT NULL CHECK (goals_against >= 0),
    CHECK (club_id <> opponent_id),
    FOREIGN KEY (club_id, season_id, competition_id) REFERENCES campaigns ON UPDATE CASCADE ON DELETE RESTRICT,
    FOREIGN KEY (tactic_id, club_id, season_id) REFERENCES tactics (tactic_id, club_id, season_id) ON UPDATE CASCADE ON DELETE RESTRICT,
    UNIQUE (match_id, club_id, season_id, tactic_id)
);

-- Composite FKs make it impossible to select an unregistered player or a role
-- belonging to another tactic. Repeated context IDs must agree with the match.
CREATE TABLE match_lineups (
    match_id text,
    club_id text NOT NULL,
    season_id text NOT NULL,
    tactic_id text NOT NULL,
    slot_code text,
    player_id text NOT NULL,
    minutes_played integer NOT NULL CHECK (minutes_played BETWEEN 0 AND 120),
    PRIMARY KEY (match_id, slot_code),
    UNIQUE (match_id, player_id),
    FOREIGN KEY (match_id, club_id, season_id, tactic_id) REFERENCES matches (match_id, club_id, season_id, tactic_id) ON UPDATE CASCADE ON DELETE CASCADE,
    FOREIGN KEY (tactic_id, slot_code) REFERENCES tactic_slots ON UPDATE CASCADE ON DELETE RESTRICT,
    FOREIGN KEY (club_id, season_id, player_id) REFERENCES registrations ON UPDATE CASCADE ON DELETE RESTRICT
);

CREATE TABLE transfers (
    transfer_id text PRIMARY KEY,
    player_id text NOT NULL REFERENCES players ON UPDATE CASCADE ON DELETE RESTRICT,
    season_id text NOT NULL REFERENCES seasons ON UPDATE CASCADE ON DELETE RESTRICT,
    from_club_id text NOT NULL REFERENCES clubs ON UPDATE CASCADE ON DELETE RESTRICT,
    to_club_id text NOT NULL REFERENCES clubs ON UPDATE CASCADE ON DELETE RESTRICT,
    transfer_date date NOT NULL,
    fee_gbp numeric(14,2) NOT NULL CHECK (fee_gbp >= 0),
    CHECK (from_club_id <> to_club_id)
);
CREATE TABLE budgets (
    club_id text REFERENCES clubs ON UPDATE CASCADE ON DELETE RESTRICT,
    season_id text REFERENCES seasons ON UPDATE CASCADE ON DELETE RESTRICT,
    income_target_gbp numeric(14,2) NOT NULL CHECK (income_target_gbp >= 0),
    expense_limit_gbp numeric(14,2) NOT NULL CHECK (expense_limit_gbp >= 0),
    PRIMARY KEY (club_id, season_id)
);
-- Actual operating cash flows; transfers live only in transfers (no duplicate fees).
CREATE TABLE finance_entries (
    entry_id text PRIMARY KEY,
    club_id text NOT NULL REFERENCES clubs ON UPDATE CASCADE ON DELETE RESTRICT,
    season_id text NOT NULL REFERENCES seasons ON UPDATE CASCADE ON DELETE RESTRICT,
    entry_date date NOT NULL,
    category text NOT NULL CHECK (category IN ('SPONSORSHIP','TICKET','PRIZE','WAGES','OPERATIONS')),
    amount_gbp numeric(14,2) NOT NULL,
    description text NOT NULL,
    CHECK ((category IN ('SPONSORSHIP','TICKET','PRIZE') AND amount_gbp > 0)
        OR (category IN ('WAGES','OPERATIONS') AND amount_gbp < 0))
);

CREATE INDEX registrations_player_idx ON registrations (player_id);
CREATE INDEX matches_campaign_idx ON matches (club_id, season_id, competition_id);
CREATE INDEX lineups_player_idx ON match_lineups (player_id);
CREATE INDEX finance_club_season_idx ON finance_entries (club_id, season_id);

CREATE VIEW v_squad AS
SELECT r.club_id, c.club_name, r.season_id, r.player_id, p.player_name,
       p.preferred_position, r.shirt_number, r.annual_salary_gbp
FROM registrations r JOIN players p USING (player_id) JOIN clubs c USING (club_id);

CREATE VIEW v_match_results AS
SELECT m.match_id, m.club_id, m.season_id, m.competition_id, c.club_name,
       o.club_name AS opponent, m.match_date, m.venue, t.formation,
       m.goals_for, m.goals_against,
       CASE WHEN m.goals_for > m.goals_against THEN 'W'
            WHEN m.goals_for = m.goals_against THEN 'D' ELSE 'L' END AS result
FROM matches m JOIN clubs c ON c.club_id = m.club_id
JOIN clubs o ON o.club_id = m.opponent_id JOIN tactics t ON t.tactic_id = m.tactic_id;

CREATE VIEW v_trophies AS
SELECT ca.club_id, c.club_name, ca.season_id, ca.competition_id, co.competition_name
FROM campaigns ca JOIN clubs c USING (club_id) JOIN competitions co USING (competition_id)
WHERE ca.finish_status = 'CHAMPION';

-- Both sides of the transfer are derived from a SINGLE fee.
CREATE VIEW v_cash_flows AS
SELECT entry_id AS source_id, 'OPERATING' AS source_type, club_id, season_id,
       entry_date, category, amount_gbp FROM finance_entries
UNION ALL
SELECT transfer_id, 'TRANSFER', from_club_id, season_id, transfer_date, 'TRANSFER_SALE', fee_gbp FROM transfers
UNION ALL
SELECT transfer_id, 'TRANSFER', to_club_id, season_id, transfer_date, 'TRANSFER_PURCHASE', -fee_gbp FROM transfers;

CREATE VIEW v_budget_summary AS
SELECT b.club_id, b.season_id, b.income_target_gbp, b.expense_limit_gbp,
       COALESCE(SUM(CASE WHEN f.amount_gbp > 0 THEN f.amount_gbp ELSE 0 END),0) AS actual_income_gbp,
       COALESCE(SUM(CASE WHEN f.amount_gbp < 0 THEN -f.amount_gbp ELSE 0 END),0) AS actual_expense_gbp,
       COALESCE(SUM(f.amount_gbp),0) AS net_cash_flow_gbp,
       b.expense_limit_gbp - COALESCE(SUM(CASE WHEN f.amount_gbp < 0 THEN -f.amount_gbp ELSE 0 END),0) AS expense_headroom_gbp
FROM budgets b LEFT JOIN v_cash_flows f ON f.club_id=b.club_id AND f.season_id=b.season_id
GROUP BY b.club_id,b.season_id,b.income_target_gbp,b.expense_limit_gbp;
COMMIT;
