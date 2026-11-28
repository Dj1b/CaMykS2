<?php
/**
 * @brief PageIdPluginLibraryAttribute object.
 * @details Engine / Object Library
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre0
 * @date Creation: Nov 2026
 * @date Modification: Nov 2026
 * @copyright 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */

namespace CaMykS2;

/**
 * PageIdPluginLibraryAttribute class.
 */
final class PageIdPluginLibraryAttribute extends ObjectIdPluginLibraryAttribute {

    /**
     * @var object|null $pageInstance
     * @brief Cached Page instance.
     */
    protected ?object $pageInstance = null;

    /* Mark: Page instance resolution methods */

    /**
     * Return resolved Page object instance or false.
     * @return object|false
     */
    public function get_page(): object|false {
        global $CaMykS;

        /* Check for valid page ID */
        if ($this->value <= 0 || !isset($CaMykS))
            return false;

        /* Check for cached instance matching current value */
        if ($this->pageInstance !== null && isset($this->pageInstance->objectId) && $this->pageInstance->objectId == $this->value)
            return $this->pageInstance;

        /* Load SystemSitePageManager module */
        $pageManager = $CaMykS->get_module('SystemSitePageManager');
        if ($pageManager === false)
            return false;

        /* Get Page instance with current object id */
        $page = $pageManager->get_libraryInstance('Page', $this->value);
        if ($page === false)
            return false;

        /* Cache and return */
        $this->pageInstance = $page;
        return $this->pageInstance;
    }

    /* Mark: Display methods */

    /**
     * Return page display string by format.
     * @param string $format
     * @param string|null $language
     * @return string
     */
    public function get_display(string $format='title', ?string $language=null): string {
        /* Check empty / zero value */
        if ($this->value <= 0)
            return '';

        /* Try loading page object */
        $page = $this->get_page();

        /* Handle display when page cannot be resolved */
        if ($page === false) {
            return match ($format) {
                'id', 'id_title' => (string)$this->value,
                default          => '',
            };
        }

        /* Format display from page attributes */
        return match ($format) {
            'name'      => (string)$page->get_attributeValue('Name', $language),
            'menuTitle' => (string)($page->get_attributeValue('MenuTitle', $language) ?: $page->get_attributeValue('Title', $language)),
            'id'        => (string)$this->value,
            'id_title'  => '#'.$this->value.' - '.$page->get_attributeValue('Title', $language),
            'title'     => (string)$page->get_attributeValue('Title', $language),
            default     => (string)$page->get_attributeValue('Title', $language),
        };
    }

    /**
     * Return page title.
     * @param string|null $language
     * @return string
     */
    public function get_pageTitle(?string $language=null): string {
        return $this->get_display('title', $language);
    }

    /**
     * Return page name.
     * @param string|null $language
     * @return string
     */
    public function get_pageName(?string $language=null): string {
        return $this->get_display('name', $language);
    }

    /* Mark: URL & link methods */

    /**
     * Return page URL.
     * @param string|null $language
     * @param array $params
     * @return string
     */
    public function get_url(?string $language=null, array $params=array()): string {
        global $CaMykS;

        /* Check empty / zero value */
        if ($this->value <= 0 || !isset($CaMykS))
            return '';

        /* Check module or CaMykS URL generation if available */
        $pageManager = $CaMykS->get_module('SystemSitePageManager');
        if ($pageManager !== false && method_exists($pageManager, 'get_pageURL')) {
            return $pageManager->get_pageURL($this->value, $language, $params);
        }

        /* Fallback to website base URL */
        return $CaMykS->get_baseURL();
    }
}
?>
