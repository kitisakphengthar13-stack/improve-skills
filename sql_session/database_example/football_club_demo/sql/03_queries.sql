-- Run one query at a time in pgAdmin Query Tool.
-- 1. Squad and contracted annual wage commitments by season.
SELECT * FROM football.v_squad WHERE club_id='NFC' AND season_id='2026-27' ORDER BY shirt_number;
SELECT season_id, SUM(annual_salary_gbp) AS annual_salary_commitment_gbp
FROM football.v_squad WHERE club_id='NFC' GROUP BY season_id ORDER BY season_id;

-- 2. Formation, tactical roles, player names, and pitch coordinates for a match.
SELECT m.match_id, t.formation, s.slot_code, s.role_name, p.player_name,
       s.x_pct, s.y_pct, l.minutes_played
FROM football.matches m
JOIN football.tactics t ON t.tactic_id=m.tactic_id
JOIN football.match_lineups l ON l.match_id=m.match_id
JOIN football.tactic_slots s ON s.tactic_id=l.tactic_id AND s.slot_code=l.slot_code
JOIN football.players p ON p.player_id=l.player_id
WHERE m.match_id='M004' ORDER BY s.y_pct, s.x_pct;

-- 3. Match history and summary (sample fixtures, not a full season).
SELECT * FROM football.v_match_results ORDER BY match_date;
SELECT season_id, formation, COUNT(*) AS recorded_matches,
       SUM(CASE WHEN result='W' THEN 1 ELSE 0 END) AS wins,
       SUM(goals_for) AS goals_for, SUM(goals_against) AS goals_against
FROM football.v_match_results WHERE club_id='NFC' GROUP BY season_id, formation;

-- 4. Transfer history + both club names, only one source for the fee.
SELECT tr.transfer_id, p.player_name, a.club_name AS selling_club,
       b.club_name AS buying_club, tr.transfer_date, tr.fee_gbp
FROM football.transfers tr JOIN football.players p USING (player_id)
JOIN football.clubs a ON a.club_id=tr.from_club_id
JOIN football.clubs b ON b.club_id=tr.to_club_id ORDER BY tr.transfer_date;
SELECT * FROM football.v_cash_flows WHERE source_type='TRANSFER' ORDER BY source_id, amount_gbp;
SELECT * FROM football.v_budget_summary ORDER BY club_id, season_id;

-- 5. Trophy cabinet: derived from campaign outcomes.
SELECT * FROM football.v_trophies ORDER BY season_id, club_id;
SELECT club_name, COUNT(*) AS trophies FROM football.v_trophies GROUP BY club_name;

-- 6. Follow one player across all related records without opening raw files.
SELECT * FROM football.v_squad WHERE player_id='P012' ORDER BY season_id;
SELECT m.match_date, m.season_id, l.slot_code, l.minutes_played
FROM football.match_lineups l JOIN football.matches m USING (match_id)
WHERE l.player_id='P012' ORDER BY m.match_date;
SELECT * FROM football.transfers WHERE player_id='P012';
