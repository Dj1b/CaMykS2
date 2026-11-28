<?php
/**
 * @brief DurationPluginLibraryAttribute object.
 * @details Engine / Object Library
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre1
 * @date Creation: Nov 2026
 * @date Modification: Nov 2026
 * @copyright 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2;

use DateInterval;

/**
 * DurationPluginLibraryAttribute class.
 */
class DurationPluginLibraryAttribute extends PluginLibraryAttribute {

    /**
     * @var constant array SUBPARAMS
     * @brief Attribute level 3 default parameters.
     */
    protected const SUBPARAMS = array(
        'Length'        => 16,
        'AllowedUnits'  => array('s', 'm', 'h', 'd', 'w', 'M', 'y'),
        'DefaultUnit'   => 'm',
        'Min'           => null,
        'Max'           => null,
        'AllowZero'     => true,
    );

    /**
     * @var constant array UNIT_DEFINITIONS
     * @brief Unit letter to metadata mapping.
     */
    protected const UNIT_DEFINITIONS = array(
        's' => array('Key' => 'Second', 'Seconds' => 1,        'ISOPrefix' => 'T', 'ISOUpper' => 'S'),
        'm' => array('Key' => 'Minute', 'Seconds' => 60,       'ISOPrefix' => 'T', 'ISOUpper' => 'M'),
        'h' => array('Key' => 'Hour',   'Seconds' => 3600,     'ISOPrefix' => 'T', 'ISOUpper' => 'H'),
        'd' => array('Key' => 'Day',    'Seconds' => 86400,    'ISOPrefix' => '',  'ISOUpper' => 'D'),
        'w' => array('Key' => 'Week',   'Seconds' => 604800,   'ISOPrefix' => '',  'ISOUpper' => 'W'),
        'M' => array('Key' => 'Month',  'Seconds' => 2592000,  'ISOPrefix' => '',  'ISOUpper' => 'M'),
        'y' => array('Key' => 'Year',   'Seconds' => 31536000, 'ISOPrefix' => '',  'ISOUpper' => 'Y'),
    );

    /* Mark: Override PluginLibraryAttribute methods */

    /**
     * Set current value.
     * @param mixed $value
     * @param mixed $language
     * @return void
     */
    public function set_value(mixed $value, mixed $language=null): void {
        parent::set_value($this->normalise_duration($value), $language);
    }

    /**
     * Return read value from save.
     * @param mixed $value
     * @return string
     */
    protected function read_valueFromSave(mixed $value): string {
        return $this->normalise_duration($value);
    }

    /**
     * Return optimised value for save.
     * @param mixed $value
     * @return string
     */
    protected function optimise_valueToSave(mixed $value): string {
        return $this->normalise_duration($value);
    }

    /**
     * Check and optimise stored value.
     * @return boolean result
     */
    public function check_value(): bool {
        if ($this->isLocalised && is_array($this->value)) {
            foreach ($this->value as $lang => $val) {
                $normalised = $this->normalise_duration($val);
                if (!$this->is_validDuration($normalised))
                    return false;
                $this->value[$lang] = $normalised;
            }
            return true;
        }

        $normalised = $this->normalise_duration($this->value);
        if (!$this->is_validDuration($normalised))
            return false;

        $this->value = $normalised;
        return true;
    }

    /**
     * Return default value.
     * @return string
     */
    protected function get_defaultValue(): string {
        $defaultUnit = $this->params['DefaultUnit'] ?? self::SUBPARAMS['DefaultUnit'];
        if (is_null($this->defaultValue) || $this->defaultValue === '')
            return '0' . $defaultUnit;

        return $this->normalise_duration($this->defaultValue);
    }

    /**
     * Return attribute parameters for table creation in database.
     * @return array
     */
    public function export_databaseParameters(): array {
        return array(
            'Type'          => 'text',
            'Default'       => $this->defaultValue,
            'Length'        => $this->params['Length'],
            'IndexName'     => $this->params['IndexName'],
            'IndexLength'   => $this->params['IndexLength'],
            'IsUnique'      => $this->params['IsUnique'],
        );
    }

    /**
     * Load single value from header (supporting combined _val and _unit inputs).
     * @param string $name
     * @return mixed
     */
    protected function load_valueFromHeader(string $name): mixed {
        /* Check combined inputs from HTMLForm: {name}_val and {name}_unit */
        if (isset($_REQUEST[$name.'_val']) && isset($_REQUEST[$name.'_unit'])) {
            $val = trim($_REQUEST[$name.'_val']);
            $unit = trim($_REQUEST[$name.'_unit']);
            if ($val === '')
                return null;
            return $this->normalise_duration($val . $unit);
        }

        /* Check single input */
        if (!isset($_REQUEST[$name]))
            return null;

        return $this->normalise_duration($_REQUEST[$name]);
    }

    /* Mark: Data access and decomposition methods */

    /**
     * Return duration numeric value.
     * @param string|null $language
     * @return int
     */
    public function get_durationValue(?string $language=null): int {
        $parsed = $this->parse_duration($this->get_value($language));
        return $parsed['value'];
    }

    /**
     * Return duration unit letter.
     * @param string|null $language
     * @return string
     */
    public function get_durationUnit(?string $language=null): string {
        $parsed = $this->parse_duration($this->get_value($language));
        return $parsed['unit'];
    }

    /**
     * Return duration unit key.
     * @param string|null $language
     * @return string
     */
    public function get_durationUnitKey(?string $language=null): string {
        $unit = $this->get_durationUnit($language);
        return self::UNIT_DEFINITIONS[$unit]['Key'] ?? 'Minute';
    }

    /* Mark: Conversion methods */

    /**
     * Return duration in seconds.
     * @param string|null $language
     * @return int
     */
    public function get_inSeconds(?string $language=null): int {
        $parsed = $this->parse_duration($this->get_value($language));
        $factor = self::UNIT_DEFINITIONS[$parsed['unit']]['Seconds'] ?? 60;
        return $parsed['value'] * $factor;
    }

    /**
     * Return duration in minutes.
     * @param string|null $language
     * @return float
     */
    public function get_inMinutes(?string $language=null): float {
        return $this->get_inSeconds($language) / 60;
    }

    /**
     * Return duration in hours.
     * @param string|null $language
     * @return float
     */
    public function get_inHours(?string $language=null): float {
        return $this->get_inSeconds($language) / 3600;
    }

    /**
     * Return duration in days.
     * @param string|null $language
     * @return float
     */
    public function get_inDays(?string $language=null): float {
        return $this->get_inSeconds($language) / 86400;
    }

    /**
     * Return PHP DateInterval representation.
     * @param string|null $language
     * @return DateInterval
     */
    public function get_dateInterval(?string $language=null): DateInterval {
        $parsed = $this->parse_duration($this->get_value($language));
        $val = $parsed['value'];
        $unit = $parsed['unit'];

        return match ($unit) {
            's' => new DateInterval("PT{$val}S"),
            'm' => new DateInterval("PT{$val}M"),
            'h' => new DateInterval("PT{$val}H"),
            'd' => new DateInterval("P{$val}D"),
            'w' => new DateInterval("P{$val}W"),
            'M' => new DateInterval("P{$val}M"),
            'y' => new DateInterval("P{$val}Y"),
            default => new DateInterval("PT{$val}M"),
        };
    }

    /* Mark: Display methods */

    /**
     * Return simple duration display.
     * @param string $format 'text' or 'short'
     * @param string|null $language
     * @return string
     */
    public function get_display(string $format='text', ?string $language=null): string {
        $parsed = $this->parse_duration($this->get_value($language));

        if ($format === 'short')
            return $parsed['value'] . $parsed['unit'];

        return $this->format_unitText($parsed['value'], $parsed['unit']);
    }

    /**
     * Return optimised multi-unit display (ex: 90s => 1 minute, 30 secondes ; 80h => 3 jours, 8 heures).
     * @param string|null $language
     * @return string
     */
    public function get_optimisedDisplay(?string $language=null): string {
        $parsed = $this->parse_duration($this->get_value($language));
        $value = $parsed['value'];
        $unit = $parsed['unit'];

        /* Specific case: 0 */
        if ($value === 0)
            return $this->format_unitText(0, $unit);

        /* Handle calendar units (Month, Year) directly */
        if ($unit === 'y') {
            return $this->format_unitText($value, 'y');
        } elseif ($unit === 'M') {
            $years = intdiv($value, 12);
            $months = $value % 12;
            $parts = array();
            if ($years > 0)
                $parts[] = $this->format_unitText($years, 'y');
            if ($months > 0)
                $parts[] = $this->format_unitText($months, 'M');
            return implode(', ', $parts);
        }

        /* Fixed second-based units (s, m, h, d, w): calculate exact cascades */
        $totalSeconds = $this->get_inSeconds($language);
        $unitsCascade = array(
            'w' => 604800,
            'd' => 86400,
            'h' => 3600,
            'm' => 60,
            's' => 1,
        );

        /* Build cascade list up to the original unit scale if smaller */
        $parts = array();
        $remaining = $totalSeconds;

        foreach ($unitsCascade as $u => $secondsInUnit) {
            if ($remaining >= $secondsInUnit) {
                $count = intdiv($remaining, $secondsInUnit);
                $parts[] = $this->format_unitText($count, $u);
                $remaining %= $secondsInUnit;
            }
        }

        return !empty($parts) ? implode(', ', $parts) : $this->format_unitText(0, $unit);
    }

    /**
     * Return ISO 8601 duration representation (ex: PT1M30S, P3DT8H, P100Y).
     * @param string|null $language
     * @return string
     */
    public function get_ISO8601Display(?string $language=null): string {
        $parsed = $this->parse_duration($this->get_value($language));
        $value = $parsed['value'];
        $unit = $parsed['unit'];

        if ($value === 0)
            return 'PT0S';

        /* Calendar units */
        if ($unit === 'y')
            return "P{$value}Y";
        if ($unit === 'M') {
            $years = intdiv($value, 12);
            $months = $value % 12;
            $iso = 'P';
            if ($years > 0) $iso .= "{$years}Y";
            if ($months > 0) $iso .= "{$months}M";
            return $iso;
        }

        /* Second-based units */
        $totalSeconds = $this->get_inSeconds($language);
        $days = intdiv($totalSeconds, 86400);
        $remainder = $totalSeconds % 86400;
        $hours = intdiv($remainder, 3600);
        $remainder %= 3600;
        $minutes = intdiv($remainder, 60);
        $seconds = $remainder % 60;

        $dateParts = '';
        if ($days > 0)
            $dateParts .= "{$days}D";

        $timeParts = '';
        if ($hours > 0)
            $timeParts .= "{$hours}H";
        if ($minutes > 0)
            $timeParts .= "{$minutes}M";
        if ($seconds > 0)
            $timeParts .= "{$seconds}S";

        if ($dateParts === '' && $timeParts === '')
            return 'PT0S';

        return 'P' . $dateParts . ($timeParts !== '' ? 'T' . $timeParts : '');
    }

    /**
     * Return list of available units with localized labels.
     * @return array
     */
    public function get_availableUnitsList(): array {
        global $CaMykS;
        $list = array();
        foreach ($this->params['AllowedUnits'] as $unit) {
            if (!isset(self::UNIT_DEFINITIONS[$unit]))
                continue;
            $key = self::UNIT_DEFINITIONS[$unit]['Key'];
            $label = $CaMykS->get_locale('DurationUnits_' . $key);
            $list[$unit] = $label;
        }
        return $list;
    }

    /* Mark: Internal helper methods */

    /**
     * Parse duration string to array('value' => int, 'unit' => string).
     * @param mixed $duration
     * @return array
     */
    protected function parse_duration(mixed $duration): array {
        $defaultUnit = $this->params['DefaultUnit'] ?? self::SUBPARAMS['DefaultUnit'];
        $default = array('value' => 0, 'unit' => $defaultUnit);

        if (is_array($duration)) {
            $val = isset($duration['value']) ? (int)$duration['value'] : 0;
            $unit = isset($duration['unit']) ? (string)$duration['unit'] : $defaultUnit;
            return array('value' => $val, 'unit' => $unit);
        }

        if (is_numeric($duration)) {
            return array('value' => (int)$duration, 'unit' => $defaultUnit);
        }

        if (!is_string($duration) || $duration === '')
            return $default;

        if (preg_match('/^([0-9]+)\s*([smhdwMy])$/', trim($duration), $matches)) {
            return array('value' => (int)$matches[1], 'unit' => $matches[2]);
        }

        return $default;
    }

    /**
     * Normalise duration value to standard compact string (ex: "30s", "2h").
     * @param mixed $value
     * @return string
     */
    protected function normalise_duration(mixed $value): string {
        $parsed = $this->parse_duration($value);
        return $parsed['value'] . $parsed['unit'];
    }

    /**
     * Check if normalised duration string is valid.
     * @param string $duration
     * @return boolean
     */
    protected function is_validDuration(string $duration): bool {
        if (!preg_match('/^([0-9]+)([smhdwMy])$/', $duration, $matches))
            return false;

        $value = (int)$matches[1];
        $unit = $matches[2];

        /* Check unit is allowed */
        if (!in_array($unit, $this->params['AllowedUnits']))
            return false;

        /* Check zero */
        if ($value === 0 && !$this->params['AllowZero'])
            return false;

        /* Convert to seconds for range comparison */
        $factor = self::UNIT_DEFINITIONS[$unit]['Seconds'] ?? 60;
        $seconds = $value * $factor;

        /* Check Min */
        if (!is_null($this->params['Min'])) {
            $minSec = is_numeric($this->params['Min']) ? (int)$this->params['Min'] : $this->parse_duration($this->params['Min'])['value'] * (self::UNIT_DEFINITIONS[$this->parse_duration($this->params['Min'])['unit']]['Seconds'] ?? 1);
            if ($seconds < $minSec)
                return false;
        }

        /* Check Max */
        if (!is_null($this->params['Max'])) {
            $maxSec = is_numeric($this->params['Max']) ? (int)$this->params['Max'] : $this->parse_duration($this->params['Max'])['value'] * (self::UNIT_DEFINITIONS[$this->parse_duration($this->params['Max'])['unit']]['Seconds'] ?? 1);
            if ($seconds > $maxSec)
                return false;
        }

        return true;
    }

    /**
     * Format a value and unit into localized text.
     * @param int $value
     * @param string $unit
     * @return string
     */
    protected function format_unitText(int $value, string $unit): string {
        global $CaMykS;

        if (!isset(self::UNIT_DEFINITIONS[$unit]))
            return $value . $unit;

        $key = self::UNIT_DEFINITIONS[$unit]['Key'];
        $localeKey = ($value <= 1) ? 'DurationUnit_' . $key : 'DurationUnits_' . $key;

        $unitText = null;
        if (isset($CaMykS) && is_object($CaMykS) && method_exists($CaMykS, 'get_locale')) {
            $unitText = $CaMykS->get_locale($localeKey);
        }

        /* Fallback if locale is not loaded */
        if (empty($unitText) || $unitText === $localeKey) {
            $unitText = strtolower($key) . ($value > 1 ? 's' : '');
        }

        return $value . ' ' . $unitText;
    }
}
?>
