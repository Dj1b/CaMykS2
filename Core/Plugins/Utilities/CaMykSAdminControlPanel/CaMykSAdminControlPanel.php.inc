<?php
/**
 * @brief CaMykSAdminControlPanel utility plugin.
 * @details Plugin / Utility Engine
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre1
 * @date Creation: Nov 2026
 * @date Modification: Nov 2026
 * @copyright 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2\Plugins\Utilities\CaMykSAdminControlPanel;

use CaMykS2\Plugin;
use CaMykS2\AdminModule;

/**
 * CaMykSAdminControlPanel class.
 */
final class CaMykSAdminControlPanel extends Plugin {

    /**
     * @var array $categories
     * @brief Categorised admin module buttons.
     */
    protected array $categories = array();

    /**
     * @var array $categoryList
     * @brief Ordered category definition list.
     */
    protected array $categoryList = array(
        'personal',
        'content',
        'users',
        'configuration',
        'monitoring',
        'tools',
        'other',
    );

    /**
     * Class constructor.
     * @param string|null $location
     * @return void
     */
    public function __construct(?string $location=null) {
        /* Override Plugin variables */
        $this->pluginType = 'Utility';

        /* Execute parent construct */
        parent::__construct($location);
    }

    /* Mark: Override Plugin methods */

    /**
     * Initialise plugin in admin mode.
     * @param array $params
     * @return void
     */
    public function initialise(array $params=array()): void {
        global $CaMykS;

        /* Execute parent initialise */
        parent::initialise($params);

        /* Load locales */
        $this->load_locales();

        /* Load admin style */
        $this->add_styleFile('AdminControlPanel.css');

        /* Build module categories structure */
        $this->categories = array();
        foreach ($this->categoryList as $cat) {
            $this->categories[$cat] = array(
                'name'      => $cat,
                'title'     => $this->get_locale('Category_'.$cat),
                'icon'      => $this->get_fileURL('Images/Categories/'.ucfirst($cat).'.svg'),
                'buttons'   => array(),
            );
        }

        /* Collect and build admin modules buttons */
        $this->load_adminModuleButtons();

        /* Define default layout */
        $this->selectedLayout = 'Main';
    }

    /* Mark: Module discovery methods */

    /**
     * Load admin module buttons from enabled admin modules.
     * @return void
     */
    private function load_adminModuleButtons(): void {
        global $CaMykS;

        /* Retrieve enabled admin modules */
        $modules = $CaMykS->get_enabledModules('Admin');

        /* If no database-registered enabled modules found, fallback to available admin modules */
        if (empty($modules)) {
            $modules = $CaMykS->get_availableModules(array('Type' => 'Admin'));
        }

        /* Iterate over modules to collect buttons */
        foreach ($modules as $moduleName => $module) {
            /* If module is string or needs loading */
            if (!is_object($module)) {
                $module = $CaMykS->get_module($moduleName, true);
            }

            if ($module === false or !is_object($module)) {
                continue;
            }

            /* Retrieve buttons from module */
            $buttons = $module->get_adminControlPanelButton();

            if ($buttons === false) {
                continue;
            } elseif (isset($buttons['title'])) {
                /* Single button returned as associative array */
                $buttons = array($buttons);
            }

            /* Add buttons to corresponding categories */
            foreach ($buttons as $button) {
                if (!is_array($button) or empty($button['title'])) {
                    continue;
                }

                $cat = $button['category'] ?? 'other';
                if (!isset($this->categories[$cat])) {
                    $cat = 'other';
                }

                /* Ensure default icon from category icon if module did not provide one */
                if (empty($button['icon'])) {
                    $button['icon'] = $this->categories[$cat]['icon'];
                }

                /* Ensure default link if missing */
                if (empty($button['link'])) {
                    $button['link'] = $CaMykS->get_adminLink($module->get_libraryName());
                }

                $this->categories[$cat]['buttons'][] = $button;
            }
        }
    }
}
?>
