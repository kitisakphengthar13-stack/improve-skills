-- Safe laboratory. Execute THE ENTIRE script (including ROLLBACK) in pgAdmin.
-- No permanent changes. Expected rejections are caught, unexpected errors propagate.
BEGIN;
SET LOCAL search_path TO football, public;

-- 1. Changing a single transfer fee changes cash flow for both clubs.
UPDATE transfers SET fee_gbp=2500000 WHERE transfer_id='TR001';
SELECT source_id, club_id, amount_gbp FROM v_cash_flows WHERE source_id='TR001';
SELECT * FROM v_budget_summary WHERE season_id='2026-27' AND club_id IN ('NFC','RVC');

-- 2. Changing a draft tactic's key cascades to its roles (ON UPDATE CASCADE).
UPDATE tactics SET tactic_id='T_DRAFT_RENAMED' WHERE tactic_id='T_DRAFT';
SELECT * FROM tactic_slots WHERE tactic_id='T_DRAFT_RENAMED';

-- 3. Delete the unused tactic; its 11 child slots are automatically deleted.
DELETE FROM tactics WHERE tactic_id='T_DRAFT_RENAMED';
SELECT COUNT(*) AS remaining_draft_slots FROM tactic_slots WHERE tactic_id='T_DRAFT_RENAMED';

-- 4. DB protects match history and rejects a player not registered for the club/season.
DO $$
BEGIN
    BEGIN
        DELETE FROM players WHERE player_id='P001';
        RAISE EXCEPTION 'Expected a foreign key rejection when deleting a registered player';
    EXCEPTION WHEN foreign_key_violation THEN
        RAISE NOTICE 'PASS: registered player deletion rejected';
    END;
    BEGIN
        DELETE FROM tactics WHERE tactic_id='T26';
        RAISE EXCEPTION 'Expected a foreign key rejection when deleting a used tactic';
    EXCEPTION WHEN foreign_key_violation THEN
        RAISE NOTICE 'PASS: tactic used by historical matches cannot be deleted';
    END;
    BEGIN
        UPDATE match_lineups SET player_id='P012' WHERE match_id='M004' AND slot_code='ST';
        RAISE EXCEPTION 'Expected a foreign key rejection for an unregistered player';
    EXCEPTION WHEN foreign_key_violation THEN
        RAISE NOTICE 'PASS: player not registered for this club and season rejected';
    END;
END $$;

-- 5. Trophy view changes immediately when a campaign is marked champion.
UPDATE campaigns SET finish_status='CHAMPION'
WHERE club_id='NFC' AND season_id='2026-27' AND competition_id='CUP';
SELECT * FROM v_trophies WHERE club_id='NFC';

-- 6. A match correction deletion cascades to its lineups, not to player records.
DELETE FROM matches WHERE match_id='M006';
SELECT COUNT(*) AS remaining_lineup FROM match_lineups WHERE match_id='M006';

-- Assertions verify the successful cases before rolling back.
DO $$
BEGIN
    IF (SELECT COUNT(*) FROM v_cash_flows WHERE source_id='TR001' AND abs(amount_gbp)=2500000) <> 2
       OR EXISTS (SELECT 1 FROM tactic_slots WHERE tactic_id IN ('T_DRAFT','T_DRAFT_RENAMED'))
       OR NOT EXISTS (SELECT 1 FROM v_trophies WHERE club_id='NFC' AND season_id='2026-27' AND competition_id='CUP')
       OR EXISTS (SELECT 1 FROM match_lineups WHERE match_id='M006')
       OR NOT EXISTS (SELECT 1 FROM players WHERE player_id='P001') THEN
       RAISE EXCEPTION 'Relationship test failed';
    END IF;
    RAISE NOTICE 'PASS: cascade, derived finances, trophies, and history protection';
END $$;
ROLLBACK;
-- Original data is unchanged. View the Messages tab for PASS notices.
