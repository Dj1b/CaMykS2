<?php
/**
 * @brief HTML Form.
 * @details Engine / Object Library
 * @author CaMykS Team <CaMykS.contact@gmail.com>
 * @version 1.0pre7
 * @date Creation: Mar 2020
 * @date Modification: Nov 2026
 * @copyright 2020 - 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2;

/**
 * HTMLForm class, can be extended.
 */
class HTMLForm extends CaMykSLibrary {
    /**
     * @var string $status
     * @brief Form status
     */
    protected string $status = 'initiated'; // opened, closed

    /**
     * @var boolean $useJS
     * @brief Do the form use client side scripts to add controls on inputs.
     */
    protected bool $useJS = false;

    /**
     * @var integer $uploadLimit
     * @brief Files upload limit.
     */
    protected int $uploadLimit = 0;

    /**
     * @var object|null $editedLibrary
     * @brief Link to library object for automatic default values and attribute parameters.
     */
    protected ?object $editedLibrary = null;

    /**
     * @var array $hiddens
     * @brief Form hidden value list.
     */
    protected array $hiddens = array();

    /**
     * @var integer $inputsCount
     * @brief Form inputs counter.
     */
    protected int $inputsCount = 0;

    /**
     * @var integer $inputsLimit
     * @brief Form input limit.
     */
    protected ?int $inputsLimit = null;

    /**
     * @var array $inputsLimitUniques
     * @brief Form stored unique input names.
     */
    protected array $inputsLimitUniques = array();

    /**
     * @var boolean $inputsLimitReached
     * @brief Form input limit reached.
     */
    protected bool $inputsLimitReached = false;

    /**
     * @var integer $tabIndex
     * @brief Form tabulation index.
     */
    protected int $tabIndex = -1;

    /**
     * Class constructor.
     * @param array $params
     * @return void
     */
    public function __construct(array $params=array()) {
        /* Default params */
        $defaultParams = array('Id'=>'', 'Name'=>'form', 'Action'=>'', 'Method'=>'POST', 'OnSubmit'=>'', 'Target'=>'');
        $params = array_merge($defaultParams, $params);

        /* Parent construct */
        parent::__construct($params);

        /* Set up inputs limit */
        $this->inputsLimit = ini_get('max_input_vars');
    }

    /* Mark: Settings methods */

    /**
     * Define file upload limit.
     * @param mixed $limit
     * @return void
     */
    public function set_uploadLimit(mixed $limit=0): void {
        /* Read integer value */

        /* Read text value */

        /* Check limit with PHP limit */

        /* Try to raise PHP limit if necessary */

        /* Update form limit */

        /* Add hidden input form */

    }

    /**
     * Define edited library.
     * @param object $library
     * @return void
     */
    public function set_library(object &$library): void {
        $this->editedLibrary = &$library;
    }

    /**
     * Return edited library.
     * @return object|null
     */
    public function get_library(): ?object {
        return $this->editedLibrary;
    }

    /**
     * Insert hidden value.
     * @param string $name
     * @param mixed $value
     * @param array $attributes
     */
    public function add_hidden(string $name, mixed $value, array $attributes=array()): void {
        $this->hiddens[$name] = array_merge(array('name'=>$name, 'default'=>$value), $attributes);
    }

    /**
     * Enable client side scripts for input controls.
     * @return void
     */
    public function enable_JSControls(): void {
        global $CaMykS;

        /* Set up internal variable */
        $this->useJS = true;

        /* Load master script file */
        $CaMykS->load_engineJSFile('HTMLForm.js', 'Objects', array('async'=>''));

        /* Declare form : to do */
    }

    /* Mark: Data gathering methods */

    /**
     * Return form name.
     * @return string
     */
    public function get_name(): string {
        return $this->params['Name'];
    }

    /**
     * Return current form, HTML submit link.
     * @return string
     */
    public function get_HTMLSubmitLink(): string {
        return 'javascript:document.'.$this->get_name().'.submit();';
    }

    /**
     * Return current form, javascript submit link.
     * @return string
     */
    public function get_JSSubmitLink(): string {
        return 'document.'.$this->get_name().'.submit();';
    }

    /* Mark: Main display methods */

    /**
     * Display form header.
     * @return void
     */
    public function display_header(): void {
        /* Check status */
        if ($this->status != 'initiated')
            return;

        /* Build tag */
        $tag = '<form';
        $tag .= ' id="'.$this->get_id().'"';
        $tag .= ' name="'.$this->params['Name'].'"';
        $tag .= ' action="'.$this->params['Action'].'"';
        $tag .= ' method="'.$this->params['Method'].'"';
        if ($this->uploadLimit > 0)
            $tag .= ' enctype="multipart/form-data"';
        if ($this->params['Target'] != '')
            $tag .= ' target="'.$this->params['Target'].'"';
        if ($this->params['OnSubmit'] != '')
            $tag .= ' onsubmit="'.$this->params['OnSubmit'].'"';
        $tag .= ">\n";

        /* Display tag */
        echo $tag;

        /* Update status */
        $this->status = 'opened';
    }

    /**
     * Display form hiddens.
     * @return string
     */
    public function display_hiddens(): void {
        /* Check status */
        if ($this->status != 'opened')
            return;

        /* Display all hidden inputs */
        foreach ($this->hiddens as $hidden) {
            $this->display_hiddenInput($hidden);
            echo "\n";
        }
    }

    /**
     * Display form footer.
     * @return string
     */
    public function display_footer(): void {
        /* Check status */
        if ($this->status != 'opened')
            return;

        /* Display tag */
        echo '</form>';

        /* Update status */
        $this->status = 'closed';
    }

    /* Mark: Generic input display methods */

    /**
     * Display input.
     * @param array $params
     * @return void
     */
    public function display_input(array $params=array()): void {
        /* Merge default value and attribute params from edited library if available */
        if (!empty($params['name']) && $this->editedLibrary !== null) {
            $attrName = $params['name'];
            $language = $params['language'] ?? null;

            /* Check for attribute parameters */
            if (method_exists($this->editedLibrary, 'get_attribute')) {
                $attr = $this->editedLibrary->get_attribute($attrName);
                if ($attr !== false) {
                    /* Check and dispatch automatically by attribute type when input type is not specified */
                    if (!isset($params['type'])) {
                        if ($attr instanceof PageIdPluginLibraryAttribute) {
                            $this->display_pageIdInput($params);
                            return;
                        }
                        if ($attr instanceof DurationPluginLibraryAttribute) {
                            $this->display_durationInput($params);
                            return;
                        }
                        if ($attr instanceof DatePluginLibraryAttribute) {
                            $this->display_dateInput($params);
                            return;
                        }
                        if ($attr instanceof PasswordPluginLibraryAttribute) {
                            $params['type'] = 'password';
                        } elseif ($attr instanceof ListItemPluginLibraryAttribute) {
                            $params['type'] = 'select';
                            if (!isset($params['values']))
                                $params['values'] = $attr->get_param('Values', array());
                        } elseif ($attr instanceof BooleanPluginLibraryAttribute) {
                            $params['type'] = 'checkbox';
                        } elseif ($attr instanceof IntegerPluginLibraryAttribute || $attr instanceof FloatPluginLibraryAttribute) {
                            $params['type'] = 'number';
                            if ($attr instanceof PricePluginLibraryAttribute && !isset($params['step']))
                                $params['step'] = '0.01';
                        } elseif ($attr instanceof TextPluginLibraryAttribute) {
                            $len = (int)$attr->get_param('Length');
                            if ($len > 255) {
                                $this->display_textAreaInput($params);
                                return;
                            }
                            $params['type'] = 'text';
                        }
                    }

                    /* Apply attribute constraints if not already defined in input params */
                    if (!isset($params['maxlength']) && ($len = $attr->get_param('Length')) !== null)
                        $params['maxlength'] = (int)$len;
                    if (!isset($params['min']) && ($min = $attr->get_param('Min')) !== null)
                        $params['min'] = $min;
                    if (!isset($params['max']) && ($max = $attr->get_param('Max')) !== null)
                        $params['max'] = $max;
                    if (!isset($params['required']) && $attr->get_param('Mandatory') === true)
                        $params['required'] = true;
                }
            }

            /* Check for default value */
            if (!array_key_exists('default', $params) || $params['default'] === null) {
                if (method_exists($this->editedLibrary, 'get_attributeValue'))
                    $params['default'] = $this->editedLibrary->get_attributeValue($attrName, $language);
                elseif (isset($this->editedLibrary->$attrName))
                    $params['default'] = $this->editedLibrary->$attrName;
            }
        }

        /* Load new input */
        $input = new HTMLFormInput($params, $this);

        /* Check inputs limit */
        if ($this->check_inputsLimit(1))
            $input->display();
    }

    /* Mark: Basic inputs display methods */

    /**
     * Display hidden input.
     * @param array $params
     * @return void
     */
    public function display_hiddenInput(array $params=array()): void {
        $this->display_input(array_merge(array('type'=>'hidden'), $params));
    }

    /**
     * Display submit input.
     * @param array $params
     * @return void
     */
    public function display_submitInput(array $params=array()): void {
        $this->display_input(array_merge(array('type'=>'submit', 'name'=>'formSubmit'), $params));
    }

    /**
     * Display invisible/hidden submit input to enable form submission on Enter key.
     * @param array $params
     * @return void
     */
    public function display_hiddenSubmitInput(array $params=array()): void {
        $this->display_input(array_merge(array(
            'type'      => 'submit',
            'name'      => 'formSubmit',
            'tabindex'  => '-1',
            'style'     => 'display: none;',
        ), $params));
    }

    /**
     * Display text input.
     * @param array $params
     * @return void
     */
    public function display_textInput(array $params=array()): void {
        $this->display_input(array_merge(array('type'=>'text'), $params));
    }

    /**
     * Display textarea input.
     * @param array $params
     * @return void
     */
    public function display_textAreaInput(array $params=array()): void {
        $this->display_input(array_merge(array('type'=>'textarea'), $params));
    }

    /**
     * Display password input.
     * @param array $params
     * @return void
     */
    public function display_passwordInput(array $params=array()): void {
        $this->display_input(array_merge(array('type'=>'password'), $params));
    }

    /**
     * Display select input.
     * @param array $params
     * @return void
     */
    public function display_selectInput(array $params=array()): void {
        $this->display_input(array_merge(array('type'=>'select'), $params));
    }

    /**
     * Display checkbox input.
     * @param array $params
     * @return void
     */
    public function display_checkboxInput(array $params=array()): void {
        $this->display_input(array_merge(array('type'=>'checkbox'), $params));
    }

    /**
     * Display number input.
     * @param array $params
     * @return void
     */
    public function display_numberInput(array $params=array()): void {
        $this->display_input(array_merge(array('type'=>'number'), $params));
    }

    /* Mark: Advanced inputs display methods */

    /**
     * Display PageId input (hidden input + disabled title input + link icon).
     * @param array $params
     * @return void
     */
    public function display_pageIdInput(array $params=array()): void {
        $name = $params['name'] ?? '';
        $language = $params['language'] ?? null;
        $class = $params['class'] ?? '';

        /* Resolve default value and page title */
        $default = $params['default'] ?? null;
        $pageTitle = '';

        if ($default === null && $this->editedLibrary !== null && method_exists($this->editedLibrary, 'get_attribute')) {
            $attr = $this->editedLibrary->get_attribute($name);
            if ($attr instanceof PageIdPluginLibraryAttribute) {
                $default = $attr->get_value($language);
                $pageTitle = $attr->get_pageTitle($language);
            }
        }

        if ($default === null && isset($params['name']) && $this->editedLibrary !== null) {
            $default = $this->editedLibrary->get_attributeValue($name, $language) ?? 0;
        }

        /* Generate input IDs */
        $inputId = $params['id'] ?? ($this->get_id().'_'.$name);

        echo '<span class="pageIdInput '.($class != '' ? $class : '').'">';

        /* Hidden input holding the numeric page ID */
        $this->display_hiddenInput(array(
            'name'      => $name,
            'id'        => $inputId.'_value',
            'default'   => (int)$default,
            'language'  => $language,
        ));

        /* Disabled text input displaying the current page title */
        $this->display_textInput(array(
            'name'      => $name.'_title_display',
            'id'        => $inputId.'_title',
            'default'   => $pageTitle,
            'disabled'  => 'disabled',
            'class'     => 'pageIdTitleInput',
        ));

        /* Selector link with icon */
        $link = $params['selectorLink'] ?? 'javascript:void(0);';
        $iconTitle = $params['selectorTitle'] ?? 'Select page';

        echo '<a href="'.$link.'" class="pageSelectorLink" id="'.$inputId.'_selector" title="'.$iconTitle.'">';
        echo '<span class="pageSelectorIcon">&#128196;</span>';
        echo '</a>';

        echo '</span>';
    }

    /**
     * Display Duration input (number input + select of units).
     * @param array $params
     * @return void
     */
    public function display_durationInput(array $params=array()): void {
        global $CaMykS;

        $name = $params['name'] ?? '';
        $language = $params['language'] ?? null;
        $class = $params['class'] ?? '';
        $inputId = $params['id'] ?? ($this->get_id().'_'.$name);

        /* Resolve default numeric value and unit */
        $numValue = '';
        $unitValue = 'm';
        $allowedUnits = array('s', 'm', 'h', 'd', 'w', 'M', 'y');

        if ($this->editedLibrary !== null && method_exists($this->editedLibrary, 'get_attribute')) {
            $attr = $this->editedLibrary->get_attribute($name);
            if ($attr instanceof DurationPluginLibraryAttribute) {
                $numValue = $attr->get_durationValue($language);
                $unitValue = $attr->get_durationUnit($language);
                $allowedUnits = $attr->get_param('AllowedUnits', $allowedUnits);
            }
        }

        if (isset($params['default'])) {
            if (is_numeric($params['default'])) {
                $numValue = (int)$params['default'];
            } elseif (is_string($params['default']) && preg_match('/^(\d+)([smhdwMy]?)$/', $params['default'], $m)) {
                $numValue = (int)$m[1];
                if (!empty($m[2])) $unitValue = $m[2];
            }
        }

        /* Build unit select values from locales */
        $unitOptions = array();
        $unitKeys = array(
            's' => 'Unit_Second',
            'm' => 'Unit_Minute',
            'h' => 'Unit_Hour',
            'd' => 'Unit_Day',
            'w' => 'Unit_Week',
            'M' => 'Unit_Month',
            'y' => 'Unit_Year',
        );

        foreach ($allowedUnits as $u) {
            $locKey = $unitKeys[$u] ?? 'Unit_Minute';
            $unitOptions[$u] = isset($CaMykS) ? $CaMykS->get_locale($locKey, 'Units') : $u;
        }

        echo '<span class="durationInput '.($class != '' ? $class : '').'">';

        /* Numeric value input */
        $this->display_numberInput(array(
            'name'      => $name.'_val',
            'id'        => $inputId.'_val',
            'default'   => $numValue,
            'min'       => $params['min'] ?? 0,
            'max'       => $params['max'] ?? null,
            'class'     => 'durationValueInput',
        ));

        /* Unit select input */
        $this->display_selectInput(array(
            'name'      => $name.'_unit',
            'id'        => $inputId.'_unit',
            'default'   => $unitValue,
            'values'    => $unitOptions,
            'class'     => 'durationUnitInput',
        ));

        echo '</span>';
    }

    /**
     * Display Date input (native HTML5 date/datetime-local/time by default, or legacy segmented).
     * @param array $params
     * @return void
     */
    public function display_dateInput(array $params=array()): void {
        $name = $params['name'] ?? '';
        $language = $params['language'] ?? null;
        $mode = $params['mode'] ?? 'native'; // 'native' or 'legacy'
        $format = $params['format'] ?? 'DateTime'; // 'DateTime', 'Date', 'Time'

        /* Resolve format and default timestamp from edited library if available */
        if ($this->editedLibrary !== null && method_exists($this->editedLibrary, 'get_attribute')) {
            $attr = $this->editedLibrary->get_attribute($name);
            if ($attr instanceof DatePluginLibraryAttribute) {
                $format = $attr->get_param('Format', $format);
            }
        }

        /* Resolve timestamp default */
        $defaultTs = $params['default'] ?? null;
        if ($defaultTs === null && $this->editedLibrary !== null) {
            if (method_exists($this->editedLibrary, 'get_attributeValue'))
                $defaultTs = $this->editedLibrary->get_attributeValue($name, $language);
            elseif (isset($this->editedLibrary->$name))
                $defaultTs = $this->editedLibrary->$name;
        }

        if (is_string($defaultTs) && !is_numeric($defaultTs))
            $defaultTs = strtotime($defaultTs);
        $defaultTs = (int)$defaultTs;

        /* Dispatch regarding mode */
        if ($mode === 'legacy') {
            $this->display_legacyDateInput($params, $defaultTs, $format);
        } else {
            $this->display_nativeDateInput($params, $defaultTs, $format);
        }
    }

    /**
     * Display native HTML5 Date input.
     * @param array $params
     * @param int $defaultTs
     * @param string $format
     * @return void
     */
    protected function display_nativeDateInput(array $params, int $defaultTs, string $format): void {
        $name = $params['name'] ?? '';
        $class = $params['class'] ?? '';

        /* Determine HTML5 input type and formatted value */
        switch ($format) {
            case 'Date':
                $htmlType = 'date';
                $formattedValue = ($defaultTs > 0) ? date('Y-m-d', $defaultTs) : '';
                break;
            case 'Time':
                $htmlType = 'time';
                $formattedValue = ($defaultTs > 0) ? date('H:i', $defaultTs) : '';
                break;
            case 'DateTime':
            default:
                $htmlType = 'datetime-local';
                $formattedValue = ($defaultTs > 0) ? date('Y-m-d\TH:i', $defaultTs) : '';
                break;
        }

        /* Forward to standard input display */
        $this->display_input(array_merge($params, array(
            'type'      => $htmlType,
            'name'      => $name,
            'default'   => $formattedValue,
            'class'     => 'dateInput '.($class != '' ? $class : ''),
        )));
    }

    /**
     * Display legacy segmented Date input (separate day, month, year, hours, minutes inputs).
     * @param array $params
     * @param int $defaultTs
     * @param string $format
     * @return void
     */
    protected function display_legacyDateInput(array $params, int $defaultTs, string $format): void {
        $name = $params['name'] ?? '';
        $class = $params['class'] ?? '';
        $inputId = $params['id'] ?? ($this->get_id().'_'.$name);

        echo '<span class="legacyDateInput '.($class != '' ? $class : '').'">';

        if ($format === 'Date' || $format === 'DateTime') {
            /* Day input */
            $this->display_textInput(array(
                'name'      => $name.'_day',
                'id'        => $inputId.'_day',
                'default'   => ($defaultTs > 0) ? date('d', $defaultTs) : '',
                'maxlength' => 2,
                'size'      => 2,
                'placeholder' => 'JJ',
                'class'     => 'dateDayInput',
            ));
            echo ' / ';

            /* Month select */
            $months = array(
                1=>'01', 2=>'02', 3=>'03', 4=>'04', 5=>'05', 6=>'06',
                7=>'07', 8=>'08', 9=>'09', 10=>'10', 11=>'11', 12=>'12'
            );
            $this->display_selectInput(array(
                'name'      => $name.'_month',
                'id'        => $inputId.'_month',
                'default'   => ($defaultTs > 0) ? (int)date('m', $defaultTs) : 0,
                'values'    => $months,
                'class'     => 'dateMonthInput',
            ));
            echo ' / ';

            /* Year input */
            $this->display_textInput(array(
                'name'      => $name.'_year',
                'id'        => $inputId.'_year',
                'default'   => ($defaultTs > 0) ? date('Y', $defaultTs) : '',
                'maxlength' => 4,
                'size'      => 4,
                'placeholder' => 'AAAA',
                'class'     => 'dateYearInput',
            ));
        }

        if ($format === 'DateTime') {
            echo ' &agrave; ';
        }

        if ($format === 'Time' || $format === 'DateTime') {
            /* Hours input */
            $this->display_textInput(array(
                'name'      => $name.'_hours',
                'id'        => $inputId.'_hours',
                'default'   => ($defaultTs > 0) ? date('H', $defaultTs) : '',
                'maxlength' => 2,
                'size'      => 2,
                'placeholder' => 'HH',
                'class'     => 'dateHoursInput',
            ));
            echo ' : ';

            /* Minutes input */
            $this->display_textInput(array(
                'name'      => $name.'_minutes',
                'id'        => $inputId.'_minutes',
                'default'   => ($defaultTs > 0) ? date('i', $defaultTs) : '',
                'maxlength' => 2,
                'size'      => 2,
                'placeholder' => 'MM',
                'class'     => 'dateMinutesInput',
            ));
        }

        echo '</span>';
    }

    /* Mark: Advanced select inputs display methods */

    /**
     * Display a select input with boolean values.
     * @param array $params
     * @return void
     */
    public function display_booleanSelectInput(array $params=array()): void {
        /* Merge with specific params */
        $params = array_merge(array('values' => array(
            0 => $this->get_locale('No'),
            1 => $this->get_locale('Yes'),
        )), $params);

        /* Display select input */
        $this->display_selectInput($params);
    }

    /* Mark: Advanced checkbox input display methods */

    /**
     * Display a toggle switch input.
     * @param array $params
     * @return void
     */
    public function display_toggleSwitchInput(array $params=array()): void {
        /* Merge with specific params */
        $params = array_merge(array(
            'name'      => '',
            'offValue'  => 0,
        ), $params);

        /* Display toggle switch */
        echo '<label class="toggleSwitchInput">';
        $this->display_hiddenInput(array('name'=>$params['name'], 'default'=>$params['offValue']));
        $this->display_checkboxInput($params);
        echo '<span class="switcher"></span>';
        echo '</label>';
    }

    /* Mark: TabIndex related methods */

    /**
     * Start tabulation index.
     * @return void
     */
    public function start_tabIndex(): void {
        $this->tabIndex = 0;
    }

    /**
     * Return next tabulation index value
     * @return integer
     */
    public function get_nextTabIndex(): int {
        if ($this->tabIndex > 0)
            return ++$this->tabIndex;
        return 0;
    }

    /* Mark: Protected methods */

    /**
     * Return form id.
     * @return string
     */
    protected function get_id(): string {
        return ($this->params['Id'] != '' ? $this->params['Id'] : $this->params['Name']);
    }

    /**
     * Check max input vars limit.
     * @param integer $items
     * @param string $name
     * @return boolean result
     */
    protected function check_inputsLimit(int $items=1, ?string $name=null): bool {
        global $camyks;

        /* Check if limit has already been reached */
        if ($this->inputsLimitReached)
            return false;

        /* Update count value */
        $this->inputsCount += $items;

        /* Check count value */
        if ($this->inputsLimit !== false and $this->inputsCount >= $this->inputsLimit) {
            /* Send error with input name */


            /* Return failure */
            return false;
        }

        /* Return success */
        return true;
    }
}
?>
