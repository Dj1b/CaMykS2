<?php
/**
 * @brief SystemConfigurationManager admin module.
 * <br />Module to manage website configuration.
 * @details Plugin / Module Engine
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre3
 * @date Creation: Jun 2021
 * @date Modification: Nov 2026
 * @copyright 2021 - 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2\Plugins\Modules\SystemConfigurationManager;

use CaMykS2\AdminModule;

/**
 * SystemConfigurationManager class.
 */
final class SystemConfigurationManager extends AdminModule {
    /**
     * Class constructor.
     * @param string $location
     * @return void
     */
    public function __construct($location) {
        /* Execute parent construct */
        parent::__construct($location);
    }

    /* Override Module methods */

    /* Configuration data methods */

    /**
     * Return encoding values.
     * @return array
     */
    public function get_encodingValues(): array {
        return array('UTF-8'=>'UTF-8');
    }

    /**
     * Return CMS Signature values.
     * @return array
     */
    public function get_displayCMSSignatureValues(): array {
        return array(
            0 => $this->get_locale('DisplayCMSSignature_Hidden'),
            1 => $this->get_locale('DisplayCMSSignature_Display'),
        );
    }

    /**
     * Return available themes titles, compatible with admin mode.
     * @return array
     */
    public function get_availableAdminThemesTitles(): array {
        global $CaMykS;

        /* Initialise result */
        $result = array();

        /* Load available themes from CMS */
        $themes = $CaMykS->get_availableThemes(array('AddFolder'=>true));

        /* Check themes that support admin mode */
        foreach ($themes as $name => $theme)
            if ($theme->support_adminMode()) {
                $names = explode(':', $name);
                $result[$name] = $names[1];
            }

        /* Return result */
        return $result;
    }

    /**
     * Return available themes titles, compatible with visit mode.
     * @return array
     */
    public function get_availableVisitThemesTitles(): array {
        global $CaMykS;

        /* Initialise result */
        $result = array();

        /* Load available themes from CMS */
        $themes = $CaMykS->get_availableThemes(array('AddFolder'=>true));

        /* Check themes that support visit mode */
        foreach ($themes as $name => $theme)
            if ($theme->support_visitMode()) {
                $names = explode(':', $name);
                $result[$name] = $names[1];
            }

        /* Return result */
        return $result;
    }

    /**
     * Return available templates titles, compatible with visit mode.
     * @return array
     */
    public function get_availableVisitTemplatesTitles(): array {
        global $CaMykS;

        /* Initialise result */
        $result = array();

        /* Load available templates from CMS */
        $templates = $CaMykS->get_availableTemplates(array('AddFolder'=>true));

        /* Check template that are not dedicated to admin mode */
        foreach ($templates as $name => $template)
            if ($template->libraryName !== 'AdminPage') {
                $names = explode(':', $name);
                $result[$name] = $names[1];
            }

        /* Return result */
        return $result;
    }

    /* Mark: Admin control panel methods */

    /**
     * Return button for admin control panel.
     * @return false|array
     */
    public function get_adminControlPanelButton(): false|array {
        return array(
            'title'         => $this->get_locale('PluginTitle'),
            'description'   => $this->get_locale('PluginDesc'),
            'icon'          => $this->get_fileURL('Identity/Icon.svg'),
            'category'      => 'configuration',
        );
    }
}
?>
