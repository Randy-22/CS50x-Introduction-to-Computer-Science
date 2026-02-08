-- find the person


SELECT description
FROM crime_scene_reports
WHERE month = 7 AND day = 28
AND street = 'Humphrey Street';

-- description show crime took place at 10:15am
SELECT *
FROM interviews
WHERE month = 7 AND day = 28
AND year = 2024
AND transcript LIKE '%bakery%';


-- FROM THE INTERVIEWS

-- | 161 | Ruth    | 2024 | 7     | 28  | Sometime within ten minutes of the theft, I saw the thief get into a car in the bakery parking lot and drive away. If you have security footage from the bakery parking lot, you might want to look for cars that left the parking lot in that time frame.

-- | 162 | Eugene  | 2024 | 7     | 28  | I don't know the thief's name, but it was someone I recognized. Earlier this morning, before I arrived at Emma's bakery, I was walking by the ATM on Leggett Street and saw the thief there withdrawing some money.

-- | 163 | Raymond | 2024 | 7     | 28  | As the thief was leaving the bakery, they called someone who talked to them for less than a minute. In the call, I heard the thief say that they were planning to take the earliest flight out of Fiftyville tomorrow. The thief then asked the person on the other end of the phone to purchase the flight ticket.

-- find the cars that left the parking between that times
SELECT *
FROM bakery_security_logs
WHERE month = 7
AND day = 28
AND year = 2024
AND hour = 10
AND minute BETWEEN 15 AND 25
AND activity = 'exit';

-- find the person that withdrew from the mobile money
SELECT *
FROM atm_transactions
WHERE year = 2024 AND month = 7 AND day = 28
AND atm_location = 'Leggett Street'
AND transaction_type = 'withdraw';

-- find the people that withdrew from the atm at that particular time
SELECT p.id, p.name, b.account_number
FROM bank_accounts b
JOIN people p ON p.id = b.person_id
WHERE b.account_number IN (
    SELECT account_number
    FROM atm_transactions
    WHERE year = 2024 AND month = 7 AND day = 28
      AND atm_location = 'Leggett Street'
      AND transaction_type = 'withdraw'
);

-- find the names of people whose car left the parking space
SELECT *
FROM people
WHERE license_plate IN (
    SELECT license_plate
    FROM bakery_security_logs
    WHERE month = 7
    AND day = 28
    AND year = 2024
    AND hour = 10
    AND minute BETWEEN 15 AND 25
    AND activity = 'exit'
);


-- find the people that withrew money and also thier car left the parking lot
CREATE VIEW "suspects" AS
SELECT DISTINCT p.id, p.name, p.license_plate, p.phone_number, b.account_number
FROM people p
JOIN bank_accounts b
    ON p.id = b.person_id
WHERE b.account_number IN (
    SELECT account_number
    FROM atm_transactions
    WHERE year = 2024 AND month = 7 AND day = 28
      AND atm_location = 'Leggett Street'
      AND transaction_type = 'withdraw'
)
AND p.license_plate IN (
    SELECT license_plate
    FROM bakery_security_logs
    WHERE month = 7
      AND day = 28
      AND year = 2024
      AND hour = 10
      AND minute BETWEEN 15 AND 25
      AND activity = 'exit'
);
-- these are the four suspects that withdrew money and their car also left the bakery parking lot
-- +--------+-------+---------------+----------------+----------------+
-- |   id   | name  | license_plate |  phone_number  | account_number |
-- +--------+-------+---------------+----------------+----------------+
-- | 686048 | Bruce | 94KL13X       | (367) 555-5533 | 49610011       |
-- | 514354 | Diana | 322W7JE       | (770) 555-1861 | 26013199       |
-- | 396669 | Iman  | L93JTIZ       | (829) 555-5269 | 25506511       |
-- | 467400 | Luca  | 4328GD8       | (389) 555-5198 | 28500762       |
-- +--------+-------+---------------+----------------+----------------+


-- next it to find people that made calls made calls that laasted less than a minute that day
SELECT caller, receiver, duration
FROM phone_calls
WHERE month = 7 AND day = 28
AND year = 2024
AND duration < 60;

-- +----------------+----------------+----------+
-- |     caller     |    receiver    | duration |
-- +----------------+----------------+----------+
-- | (130) 555-0289 | (996) 555-8899 | 51       |
-- | (499) 555-9472 | (892) 555-8872 | 36       |
-- | (367) 555-5533 | (375) 555-8161 | 45       |
-- | (499) 555-9472 | (717) 555-1342 | 50       |
-- | (286) 555-6063 | (676) 555-6554 | 43       |
-- | (770) 555-1861 | (725) 555-3243 | 49       |
-- | (031) 555-6622 | (910) 555-3251 | 38       |
-- | (826) 555-1652 | (066) 555-9701 | 55       |
-- | (338) 555-6650 | (704) 555-2131 | 54       |
-- +----------------+----------------+----------+

SELECT *
FROM suspects
WHERE phone_number IN (
    SELECT caller
    FROM phone_calls
    WHERE month = 7 AND day = 28
    AND year = 2024
    AND duration < 60
);

-- +--------+-------+---------------+----------------+----------------+
-- |   id   | name  | license_plate |  phone_number  | account_number |
-- +--------+-------+---------------+----------------+----------------+
-- | 686048 | Bruce | 94KL13X       | (367) 555-5533 | 49610011       |
-- | 514354 | Diana | 322W7JE       | (770) 555-1861 | 26013199       |
-- +--------+-------+---------------+----------------+----------------+


-- find the ealiest flight that leaves town
SELECT id, origin_airport_id, destination_airport_id, hour, minute
FROM flights
WHERE year = 2024 AND month = 7 AND day = 29
ORDER BY hour, minute
LIMIT 1;

-- find the passengers on that flight
SELECT p.name, p.passport_number, p.phone_number
FROM passengers pa
JOIN people p ON pa.passport_number = p.passport_number
WHERE pa.flight_id = (
    SELECT id
    FROM flights
    WHERE year = 2024 AND month = 7 AND day = 29
    ORDER BY hour, minute
    LIMIT 1
);

-- find the thief
SELECT *
FROM suspects
WHERE phone_number IN (
    SELECT caller
    FROM phone_calls
    WHERE month = 7 AND day = 28
    AND year = 2024
    AND duration < 60
)
AND phone_number IN (
    SELECT p.phone_number
    FROM passengers pa
    JOIN people p ON pa.passport_number = p.passport_number
    WHERE pa.flight_id = (
    SELECT id
    FROM flights
    WHERE year = 2024 AND month = 7 AND day = 29
    ORDER BY hour, minute
    LIMIT 1
)
);
-- The thief is Bruce

-- find where the flight was heading to
SELECT *
FROM airports
WHERE id IN (
    SELECT destination_airport_id
    FROM flights
    WHERE year = 2024 AND month = 7 AND day = 29
    ORDER BY hour, minute
    LIMIT 1
);

-- flight destination is LaGuardia Airport, New York City

-- find the accomplice
SELECT *
FROM people
WHERE phone_number IN (
    SELECT receiver
    FROM phone_calls
    WHERE caller IN (
    SELECT phone_number
    from people
    WHERE name = 'Bruce'
)
AND month = 7 AND day = 28
AND year = 2024
AND duration < 60
);

-- the accomplice is Robin



