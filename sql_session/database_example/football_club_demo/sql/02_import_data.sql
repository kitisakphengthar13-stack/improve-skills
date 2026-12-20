-- Initial import only. Execute 01_schema.sql first in a new database.
-- INSERT statements are a snapshot of the original files in raw/.
-- No Python or external file access is required. Raw file edits do not update the database.
-- After import, run 03_queries.sql one query at a time; run 04_relationship_lab.sql as a whole.
BEGIN;
SET LOCAL standard_conforming_strings = on;

INSERT INTO football.clubs (club_id, club_name, country) VALUES
    ('NFC', 'Northbridge FC', 'England'),
    ('RVC', 'River City FC', 'England'),
    ('WFC', 'Westfield FC', 'England'),
    ('AFC', 'Ashford FC', 'England');

INSERT INTO football.players (player_id, player_name, birth_date, preferred_position) VALUES
    ('P001', 'Ethan Cole', '1997-02-15', 'GK'),
    ('P002', 'Oliver Reed', '1998-03-15', 'DF'),
    ('P003', 'Liam Stone', '1999-04-15', 'DF'),
    ('P004', 'Noah Wright', '2000-05-15', 'DF'),
    ('P005', 'Lucas Grant', '2001-06-15', 'DF'),
    ('P006', 'Leo Brooks', '2002-07-15', 'MF'),
    ('P007', 'Oscar Hayes', '2003-08-15', 'MF'),
    ('P008', 'Mason Clark', '1996-09-15', 'MF'),
    ('P009', 'Harry Shaw', '1997-10-15', 'MF'),
    ('P010', 'Jack Mills', '1998-11-15', 'MF'),
    ('P011', 'Finn Walsh', '1999-12-15', 'FW'),
    ('P012', 'Theo King', '2000-01-15', 'FW'),
    ('P013', 'Adam Ford', '2001-02-15', 'DF'),
    ('P014', 'Ben Price', '2002-03-15', 'MF'),
    ('P015', 'Daniel Young', '2003-04-15', 'FW'),
    ('P016', 'Sam Scott', '1996-05-15', 'GK');

INSERT INTO football.seasons (season_id, start_date, end_date) VALUES
    ('2025-26', '2025-07-01', '2026-06-30'),
    ('2026-27', '2026-07-01', '2027-06-30');

INSERT INTO football.competitions (competition_id, competition_name, competition_type) VALUES
    ('LGE', 'National League', 'LEAGUE'),
    ('CUP', 'Federation Cup', 'CUP');

INSERT INTO football.registrations (club_id, season_id, player_id, shirt_number, annual_salary_gbp) VALUES
    ('NFC', '2025-26', 'P001', '1', '210000'),
    ('NFC', '2025-26', 'P002', '2', '240000'),
    ('NFC', '2025-26', 'P003', '3', '270000'),
    ('NFC', '2025-26', 'P004', '4', '300000'),
    ('NFC', '2025-26', 'P005', '5', '330000'),
    ('NFC', '2025-26', 'P006', '6', '360000'),
    ('NFC', '2025-26', 'P007', '7', '390000'),
    ('NFC', '2025-26', 'P008', '8', '420000'),
    ('NFC', '2025-26', 'P009', '9', '450000'),
    ('NFC', '2025-26', 'P010', '10', '480000'),
    ('NFC', '2025-26', 'P011', '11', '510000'),
    ('NFC', '2025-26', 'P012', '12', '540000'),
    ('NFC', '2025-26', 'P014', '14', '600000'),
    ('NFC', '2025-26', 'P015', '15', '630000'),
    ('NFC', '2026-27', 'P001', '1', '210000'),
    ('NFC', '2026-27', 'P002', '2', '240000'),
    ('NFC', '2026-27', 'P003', '3', '270000'),
    ('NFC', '2026-27', 'P004', '4', '300000'),
    ('NFC', '2026-27', 'P005', '5', '330000'),
    ('NFC', '2026-27', 'P006', '6', '360000'),
    ('NFC', '2026-27', 'P007', '7', '390000'),
    ('NFC', '2026-27', 'P008', '8', '420000'),
    ('NFC', '2026-27', 'P009', '9', '450000'),
    ('NFC', '2026-27', 'P010', '10', '480000'),
    ('NFC', '2026-27', 'P011', '11', '510000'),
    ('NFC', '2026-27', 'P013', '13', '570000'),
    ('NFC', '2026-27', 'P014', '14', '600000'),
    ('NFC', '2026-27', 'P015', '15', '630000'),
    ('NFC', '2026-27', 'P016', '16', '660000'),
    ('RVC', '2026-27', 'P012', '9', '500000'),
    ('WFC', '2025-26', 'P013', '4', '260000'),
    ('AFC', '2025-26', 'P016', '1', '180000');

INSERT INTO football.campaigns (club_id, season_id, competition_id, finish_status) VALUES
    ('NFC', '2025-26', 'LGE', 'CHAMPION'),
    ('NFC', '2025-26', 'CUP', 'RUNNER_UP'),
    ('RVC', '2025-26', 'CUP', 'CHAMPION'),
    ('NFC', '2026-27', 'LGE', 'IN_PROGRESS'),
    ('NFC', '2026-27', 'CUP', 'IN_PROGRESS'),
    ('RVC', '2026-27', 'LGE', 'IN_PROGRESS');

INSERT INTO football.tactics (tactic_id, club_id, season_id, tactic_name, formation, pressing, notes) VALUES
    ('T25', 'NFC', '2025-26', 'High Press', '4-2-3-1', 'HIGH', 'Press aggressively after losing possession.
Force opposition wide and close central passing lanes.
Use quick combinations and switches of play.'),
    ('T26', 'NFC', '2026-27', 'High Press', '4-2-3-1', 'HIGH', 'Press aggressively after losing possession.
Force opposition wide and close central passing lanes.
Use quick combinations and switches of play.'),
    ('T_DRAFT', 'NFC', '2026-27', 'Experimental 4-4-2', '4-4-2', 'MEDIUM', 'Experimental tactical plan. Not used in any recorded match.');

INSERT INTO football.tactic_slots (tactic_id, slot_code, role_name, x_pct, y_pct) VALUES
    ('T25', 'GK', 'Goalkeeper', 50, 8),
    ('T25', 'LB', 'Full-back', 13, 26),
    ('T25', 'LCB', 'Centre-back', 38, 24),
    ('T25', 'RCB', 'Centre-back', 62, 24),
    ('T25', 'RB', 'Full-back', 87, 26),
    ('T25', 'LDM', 'Holding midfielder', 36, 45),
    ('T25', 'RDM', 'Ball-winning midfielder', 64, 45),
    ('T25', 'LW', 'Winger', 15, 70),
    ('T25', 'CAM', 'Playmaker', 50, 68),
    ('T25', 'RW', 'Winger', 85, 70),
    ('T25', 'ST', 'Pressing forward', 50, 90),
    ('T26', 'GK', 'Goalkeeper', 50, 8),
    ('T26', 'LB', 'Full-back', 13, 26),
    ('T26', 'LCB', 'Centre-back', 38, 24),
    ('T26', 'RCB', 'Centre-back', 62, 24),
    ('T26', 'RB', 'Full-back', 87, 26),
    ('T26', 'LDM', 'Holding midfielder', 36, 45),
    ('T26', 'RDM', 'Ball-winning midfielder', 64, 45),
    ('T26', 'LW', 'Winger', 15, 70),
    ('T26', 'CAM', 'Playmaker', 50, 68),
    ('T26', 'RW', 'Winger', 85, 70),
    ('T26', 'ST', 'Pressing forward', 50, 90),
    ('T_DRAFT', 'GK', 'Goalkeeper', 50, 8),
    ('T_DRAFT', 'LB', 'Full-back', 13, 26),
    ('T_DRAFT', 'LCB', 'Centre-back', 38, 24),
    ('T_DRAFT', 'RCB', 'Centre-back', 62, 24),
    ('T_DRAFT', 'RB', 'Full-back', 87, 26),
    ('T_DRAFT', 'LM', 'Wide midfielder', 15, 52),
    ('T_DRAFT', 'LCM', 'Central midfielder', 38, 50),
    ('T_DRAFT', 'RCM', 'Central midfielder', 62, 50),
    ('T_DRAFT', 'RM', 'Wide midfielder', 85, 52),
    ('T_DRAFT', 'LS', 'Forward', 36, 85),
    ('T_DRAFT', 'RS', 'Forward', 64, 85);

INSERT INTO football.matches (match_id, club_id, season_id, competition_id, opponent_id, tactic_id, match_date, venue, goals_for, goals_against) VALUES
    ('M001', 'NFC', '2025-26', 'LGE', 'RVC', 'T25', '2025-09-06', 'HOME', '3', '1'),
    ('M002', 'NFC', '2025-26', 'LGE', 'WFC', 'T25', '2026-05-16', 'AWAY', '2', '0'),
    ('M003', 'NFC', '2025-26', 'CUP', 'RVC', 'T25', '2026-05-30', 'NEUTRAL', '1', '2'),
    ('M004', 'NFC', '2026-27', 'LGE', 'AFC', 'T26', '2026-08-08', 'HOME', '4', '1'),
    ('M005', 'NFC', '2026-27', 'LGE', 'RVC', 'T26', '2026-08-15', 'AWAY', '2', '2'),
    ('M006', 'NFC', '2026-27', 'CUP', 'WFC', 'T26', '2026-10-03', 'HOME', '3', '0');

INSERT INTO football.match_lineups (match_id, club_id, season_id, tactic_id, slot_code, player_id, minutes_played) VALUES
    ('M001', 'NFC', '2025-26', 'T25', 'GK', 'P001', '90'),
    ('M001', 'NFC', '2025-26', 'T25', 'LB', 'P002', '90'),
    ('M001', 'NFC', '2025-26', 'T25', 'LCB', 'P003', '90'),
    ('M001', 'NFC', '2025-26', 'T25', 'RCB', 'P004', '90'),
    ('M001', 'NFC', '2025-26', 'T25', 'RB', 'P005', '90'),
    ('M001', 'NFC', '2025-26', 'T25', 'LDM', 'P006', '90'),
    ('M001', 'NFC', '2025-26', 'T25', 'RDM', 'P007', '90'),
    ('M001', 'NFC', '2025-26', 'T25', 'LW', 'P008', '90'),
    ('M001', 'NFC', '2025-26', 'T25', 'CAM', 'P009', '90'),
    ('M001', 'NFC', '2025-26', 'T25', 'RW', 'P010', '90'),
    ('M001', 'NFC', '2025-26', 'T25', 'ST', 'P011', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'GK', 'P001', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'LB', 'P002', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'LCB', 'P003', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'RCB', 'P004', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'RB', 'P005', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'LDM', 'P006', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'RDM', 'P007', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'LW', 'P008', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'CAM', 'P009', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'RW', 'P010', '90'),
    ('M002', 'NFC', '2025-26', 'T25', 'ST', 'P011', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'GK', 'P001', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'LB', 'P002', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'LCB', 'P003', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'RCB', 'P004', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'RB', 'P005', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'LDM', 'P006', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'RDM', 'P007', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'LW', 'P008', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'CAM', 'P009', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'RW', 'P010', '90'),
    ('M003', 'NFC', '2025-26', 'T25', 'ST', 'P012', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'GK', 'P001', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'LB', 'P002', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'LCB', 'P003', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'RCB', 'P004', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'RB', 'P005', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'LDM', 'P006', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'RDM', 'P007', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'LW', 'P008', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'CAM', 'P009', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'RW', 'P010', '90'),
    ('M004', 'NFC', '2026-27', 'T26', 'ST', 'P011', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'GK', 'P001', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'LB', 'P002', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'LCB', 'P013', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'RCB', 'P004', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'RB', 'P005', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'LDM', 'P006', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'RDM', 'P007', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'LW', 'P008', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'CAM', 'P009', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'RW', 'P010', '90'),
    ('M005', 'NFC', '2026-27', 'T26', 'ST', 'P011', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'GK', 'P016', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'LB', 'P002', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'LCB', 'P003', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'RCB', 'P004', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'RB', 'P005', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'LDM', 'P006', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'RDM', 'P014', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'LW', 'P008', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'CAM', 'P009', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'RW', 'P010', '90'),
    ('M006', 'NFC', '2026-27', 'T26', 'ST', 'P015', '90');

INSERT INTO football.transfers (transfer_id, player_id, season_id, from_club_id, to_club_id, transfer_date, fee_gbp) VALUES
    ('TR001', 'P012', '2026-27', 'NFC', 'RVC', '2026-07-05', '2300000'),
    ('TR002', 'P013', '2026-27', 'WFC', 'NFC', '2026-07-08', '1800000'),
    ('TR003', 'P016', '2026-27', 'AFC', 'NFC', '2026-07-10', '600000');

INSERT INTO football.budgets (club_id, season_id, income_target_gbp, expense_limit_gbp) VALUES
    ('NFC', '2025-26', 12000000, 11000000),
    ('NFC', '2026-27', 16000000, 14500000),
    ('RVC', '2026-27', 9000000, 8500000);

INSERT INTO football.finance_entries (entry_id, club_id, season_id, entry_date, category, amount_gbp, description) VALUES
    ('F001', 'NFC', '2025-26', '2025-07-01', 'SPONSORSHIP', '4500000', 'Main sponsor'),
    ('F002', 'NFC', '2025-26', '2026-05-16', 'TICKET', '2100000', 'Season ticket receipts'),
    ('F003', 'NFC', '2025-26', '2026-05-17', 'PRIZE', '3000000', 'League champion prize'),
    ('F004', 'NFC', '2025-26', '2026-06-30', 'WAGES', '-4500000', 'Wages paid'),
    ('F005', 'NFC', '2025-26', '2026-06-30', 'OPERATIONS', '-1900000', 'Stadium and operations'),
    ('F006', 'NFC', '2026-27', '2026-07-01', 'SPONSORSHIP', '5500000', 'Main sponsor'),
    ('F007', 'NFC', '2026-27', '2026-10-03', 'TICKET', '850000', 'Matchday receipts to date'),
    ('F008', 'NFC', '2026-27', '2026-10-31', 'WAGES', '-2100000', 'Wages paid to date'),
    ('F009', 'NFC', '2026-27', '2026-10-31', 'OPERATIONS', '-750000', 'Operations to date'),
    ('F010', 'RVC', '2026-27', '2026-07-01', 'SPONSORSHIP', '3900000', 'Main sponsor'),
    ('F011', 'RVC', '2026-27', '2026-10-31', 'WAGES', '-1700000', 'Wages paid to date');

COMMIT;
